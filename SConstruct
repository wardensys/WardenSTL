from SCons.Environment import Environment
from SCons.Script import AddOption, GetOption, COMMAND_LINE_TARGETS
from SCons.Builder import Node, Builder
import webbrowser
import os


# Command line options and compiler flags

AddOption(
    "--compiler",
    dest="compiler",
    type="string",
    default="default",
    help="Compiler name to use: g++, clang++, cl, icpx (default is what SCons determines)"
)

AddOption(
    "--architecture",
    dest="architecture",
    type="string",
    default="native",
    help="Architecture to use: amd64, armhf, i386, ppc64le, riscv64, s390x (default is native). Only supported by clang++ and g++"
)

AddOption(
    "--cppstd",
    dest="cppstd",
    type="string",
    default="11",
    help="C++ standard to use: 98, 03, 11, 14, 17, 20 (default is C++11)"
)

AddOption(
    '--linter-autofix',
    dest='linter_autofix',
    action='store_true',
    default=False,
    help='Automatically apply clang-tidy fixes'
)

AddOption(
    '--sanitizer-type',
    dest='sanitizer_type',
    type='string',
    default='none',
    help='Type of sanitizer to use, on gcc/clang paired with USan '
    '(address - gcc/clang/msvc; thread - gcc/clang), doesn\'t work on non-native architecture'
)

AddOption(
    '--sanitizer-error',
    dest='sanitizer_error',
    action='store_true',
    default=False,
    help='Whether sanitizer errors are treated as fatal, paired with --sanitizer-type option'
)

compiler = GetOption('compiler')
cppstd = GetOption('cppstd')
sanitizerType = GetOption('sanitizer_type')
sanitizerError = GetOption('sanitizer_error')
architecture = GetOption('architecture')

ARCHITECTURES = {
    'armhf': {
        'triple': 'arm-linux-gnueabihf',
        'qemu': 'qemu-arm'
    },
    'amd64': {
        'triple': 'x86_64-linux-gnu',
        'qemu': 'qemu-x86_64'
    },
    'i386': {
        'triple': 'i686-linux-gnu',
        'qemu': 'qemu-i386'
    },
    'ppc64le': {
        'triple': 'powerpc64le-linux-gnu',
        'qemu': 'qemu-ppc64le'
    },
    'riscv64': {
        'triple': 'riscv64-linux-gnu',
        'qemu': 'qemu-riscv64'
    },
    's390x': {
        'triple': 's390x-linux-gnu',
        'qemu': 'qemu-s390x'
    }
}

GNU_COMPILER_FLAGS = [
    f'-std=c++{cppstd}', 
    '-Wall', 
    '-Wextra', 
    '-Wpedantic', 
    '-Wconversion', 
    '-Wshadow', 
    '-Werror',
    '-Wno-variadic-macros',
    '-Wno-long-long',
    '-Wno-deprecated-declarations',
    '-g',
    '-O1',
    '-fno-omit-frame-pointer'
]

COMPILER_FLAGS = {
    'g++': GNU_COMPILER_FLAGS,
    'clang++': [*GNU_COMPILER_FLAGS, '-Wno-unused-command-line-argument'],
    'icpx': [*GNU_COMPILER_FLAGS, '-Wno-unused-command-line-argument', '-Wno-c2y-extensions'],
    "cl": [f"/std:c++{cppstd}", "/W4", "/WX", "/permissive-", "/Zc:__cplusplus", "/Zc:preprocessor", "/EHsc"]
}

SYNTAX_CHECKS_FLAG = {
    'g++': '-fsyntax-only',
    'clang++': '-fsyntax-only',
    'icpx': '-fsyntax-only',
    'cl': '/Zs',
}

# Environment

env = Environment(
    ENV = os.environ,
    CXXCOMSTR = 'Compiling [$SOURCE]',
    LINKCOMSTR = 'Linking [$TARGET]',
    COMPILATIONDB_USE_ABSPATH = True
)

if compiler != 'default':
    env['CXX'] = compiler

compilerFamily = env['CXX']

# Sanitizer flags
if sanitizerType != 'none':
    if architecture != 'native': raise Exception('Sanitizers are not supported on non-native architecture')

    if compilerFamily == 'cl':
        if sanitizerType == 'address':
            env.Append(CXXFLAGS = ['/fsanitize=address', '/Zi'])
        else: raise Exception('Unsupported sanitizer type')
    elif compilerFamily == 'clang++' or compilerFamily == 'g++':
        if sanitizerType == 'address' or sanitizerType == 'thread':
            if sanitizerError: env.Append(CXXFLAGS = '-fno-sanitize-recover=all')

            env.Append(
                CXXFLAGS = f'-fsanitize=undefined,{sanitizerType}',
                LINKFLAGS = f'-fsanitize=undefined,{sanitizerType}'
            )
        else: raise Exception('Unsupported sanitizer type')
    else: raise Exception('Unsupported compiler for sanitizer') 

# Architecture compilers & flags
if architecture != 'native':
    if compilerFamily == 'g++':
        env['CXX'] = ARCHITECTURES[architecture]['triple'] + '-g++'
    elif compilerFamily == 'clang++':
        CLANG_ARCH_FLAGS = [
            f'--target={ARCHITECTURES[architecture]['triple']}',
            '--gcc-toolchain=/usr'
        ]

        env.Append(
            CXXFLAGS = CLANG_ARCH_FLAGS, 
            LINKFLAGS = [*CLANG_ARCH_FLAGS, '-fuse-ld=lld']
        )
    else: raise Exception('Unsupported compiler, fallback to native architecture')

env.Append(
    CXXFLAGS = COMPILER_FLAGS[compilerFamily],
    CPPDEFINES = [
        'DOCTEST_CONFIG_SUPER_FAST_ASSERTS',
        '__WSTL_NO_INITIALIZERLIST__',
        '__WSTL_STD_ITERATORTRAITS_SUPPORT__',
        '__WSTL_CHECK_PUSHPOP__',
        '__WSTL_EXCEPTIONS__',
        '__WSTL_EXCEPTION_LOCATION__',
        '__WSTL_CHECK_ITERATOR__',
        '__WSTL_CHECK_INDEXOPERATOR__',
        '__WSTL_MATH_SUPPORT__',
        '__WSTL_HANDLE_ERRORS__'
    ],
    CPPPATH = [
        env.Dir(f'thirdparty/{"doctest98" if cppstd == "98" else "doctest"}/doctest' ).srcnode(),
        env.Dir('include').srcnode()
    ]
)

if cppstd == '98':
    env.Append(CPPDEFINES = 'DOCTEST_CONFIG_NO_POSIX_SIGNALS')

print(f"\nUsing {compiler} compiler ({env['CXX']}), '{sanitizerType}' sanitizer.")
print(f"Compiling for '{architecture}' architecture.")
print(f"Using C++{cppstd} standard.")
print(f"\nCompiler info:\n{env.backtick(f'{env["CXX"]} {'' if env["CXX"] == 'cl' else '--version'}')}")

# Compilation database for IDE (VSCode)

env.Tool('compilation_db')
env.NoClean('.vscode/compile_commands.json')
cdb = env.CompilationDatabase('.vscode/compile_commands.json')

env.AlwaysBuild(env.Alias('cdb', cdb))

# Doxygen

def OpenDoxygen(target: list[Node], source: list[Node], env: Environment) -> None:
    '''
    Opens the Doxygen documentation in the default browser
    '''
    webbrowser.open('file://' + source[0].get_abspath())

doxygen = env.Command(
    'build/docs/html/index.html', 
    'Doxyfile', 
    env.Action('doxygen ${SOURCE}', cmdstr='Generating Doxygen documentation...')
)

if 'docs' in COMMAND_LINE_TARGETS:
    env.AlwaysBuild(doxygen)

env.Alias('docs', doxygen)
env.Clean(doxygen, 'build/docs')

env.AlwaysBuild(env.Alias(
    'open', 
    doxygen, 
    env.Action(OpenDoxygen, cmdstr="Opening documentation in default browser...")
))

# Unit tests

if architecture == 'native':
    qemuString = ''
else:
    qemuString = f'{ARCHITECTURES[architecture]['qemu']} -L /usr/{ARCHITECTURES[architecture]['triple']} '

variantDir = f'build/tests/{architecture}-{compilerFamily}'

env.VariantDir(variantDir, 'tests', duplicate=0)

tests = env.Program(variantDir + '/test', env.Glob(variantDir + '/*.cpp'))

env.AlwaysBuild(env.Alias('test', tests))

env.AlwaysBuild(env.Alias(
    'run_test', 
    tests,
    env.Action(lambda target, source, env: env.Execute(qemuString + str(source[0])), cmdstr="Running tests..."))
)

env.Clean(tests, 'build/tests')
env.Depends(tests, cdb)

# Syntax checks

if 'syntax_check' in COMMAND_LINE_TARGETS or 'cdb' in COMMAND_LINE_TARGETS:
    syntaxEnv = env.Clone(
        CXXCOMSTR = 'Syntax checking [$SOURCE]',
        CXXCOM = '$CXX $CXXFLAGS $CCFLAGS $_CCCOMCOM $SOURCES'
    )

    syntaxEnv.Append(CXXFLAGS = SYNTAX_CHECKS_FLAG[compilerFamily])
    
    testSource = syntaxEnv.Glob('tests/*.cpp')
    syntaxSource = syntaxEnv.Glob('tests/syntax_checks/*.t.cpp')

    syntaxChecks = syntaxEnv.Object([*syntaxSource, *testSource])

    env.Alias('syntax_check', syntaxChecks)

# Linter

def RunClangTidy(target: list[Node], source: list[Node], env: Environment):
    '''
    Runs clang-tidy for specified source files
    '''
    fixFlag = '--fix' if GetOption('linter_autofix') else ''

    command = ['clang-tidy', '-p', '.vscode', '--export-fixes=build/clang-tidy-fixes.yaml', fixFlag]
    command.extend([str(s) for s in source])

    return env.Execute(' '.join(command), None)

linterSource = env.Glob('tests/syntax_checks/*.t.cpp')

linter = env.Alias(
    'linter', 
    linterSource, 
    env.Action(RunClangTidy, cmdstr='Running clang-tidy...')
)

env.Depends(linter, cdb)
env.AlwaysBuild(linter)
