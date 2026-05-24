X86CPUID_DATABASE  := Tools/x86cpuid/cpuids.xml
X86CPUID           := python3 Tools/x86cpuid/cpuid.py --database $(X86CPUID_DATABASE)
X86CPUID_TEMPLATES := Tools/x86cpuid/templates