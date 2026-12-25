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
    default=None,
    help="Compiler name to use: g++, clang++, cl, icpx (default is what SCons determines)"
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
    '--sanitize-type',
    dest='sanitize_type',
    type='string',
    default='none',
    help='Type of sanitizer to use, on gcc/clang paired with USan (address - gcc/clang/msvc; thread - gcc/clang, memory - clang)'
)

compiler = GetOption('compiler')
cppstd = GetOption('cppstd')
sanitizeType = GetOption('sanitize_type')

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

if compiler is not None: 
    env['CXX'] = compiler

if sanitizeType != 'none':
    if env['CXX'] == 'cl' and sanitizeType == 'address':
        env.Append(CXXFLAGS = ['/fsanitize=address', '/Zi'])
    elif env['CXX'] == 'clang++':
        if sanitizeType == 'memory': env.Append('-fsanitize-memory-track-origins=2')
        env.Append(
            CXXFLAGS = [f'-fsanitize=undefined,{sanitizeType}', '-fno-sanitize-recover=undefined'],
            LINKFLAGS = f'-fsanitize=undefined,{sanitizeType}'
        )
    elif env['CXX'] == 'g++':
        env.Append(
            CXXFLAGS = [f'-fsanitize=undefined,{sanitizeType}', '-fno-sanitize-recover=undefined'],
            LINKFLAGS = f'-fsanitize=undefined,{sanitizeType}'
        )
    
env.Append(
    CXXFLAGS = COMPILER_FLAGS[env['CXX']],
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

print(f"\nUsing {compiler if compiler is not None else 'default'} compiler, '{sanitizeType}' sanitizer.")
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

env.VariantDir('build/tests', 'tests', duplicate=0)

tests = env.Program('build/tests/test', env.Glob('build/tests/*.cpp'))

env.AlwaysBuild(env.Alias('test', tests))

env.AlwaysBuild(env.Alias(
    'run_test', 
    tests,
    env.Action(lambda target, source, env: env.Execute(str(source[0])), cmdstr="Running tests..."))
)

env.Depends(tests, cdb)

# Syntax checks

if 'syntax_check' in COMMAND_LINE_TARGETS or 'cdb' in COMMAND_LINE_TARGETS:
    syntaxEnv = env.Clone(
        CXXCOMSTR = 'Syntax checking [$SOURCE]',
        CXXCOM = '$CXX $CXXFLAGS $CCFLAGS $_CCCOMCOM $SOURCES'
    )

    syntaxEnv.Append(CXXFLAGS = SYNTAX_CHECKS_FLAG[syntaxEnv['CXX']])
    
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
