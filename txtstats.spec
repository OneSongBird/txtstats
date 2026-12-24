Name:           txtstats
Version:        0.0.1
Release:        alt1
Group:          Other
License:        MIT
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/12_InstallPackaging
Source:         %name-%version.tar.gz
Summary:        Package txtstats

BuildRequires: doxygen autoconf automake autoconf-archive graphviz fonts-ttf-freefont libtool libcheck-devel

%description
Package txtstats
Done for LecturesCMC/LinuxApplicationDevelopment2026/12_InstallPackaging.

%package -n libtxtstats
Summary: Text statistics
Group: Other
%description -n libtxtstats
Shared memory

%package -n libtxtstats-devel
Summary: Development files for libtxtstats
Group: Other
%description -n libtxtstats-devel
Development files for libtxtstats

%prep
%setup

%conf
%autoreconf
%configure --enable-gcov

%make
%make_build

%install
%makeinstall_std

%files
%_bindir/%name
%_man1dir/*
%_datadir/locale/ru/LC_MESSAGES/txtstats.mo

%files -n libtxtstats
%_libdir/libtxtstats.so.*

%files -n libtxtstats-devel
%doc %_defaultdocdir/%name
%_libdir/libtxtstats.so
%_includedir/libtxtstats.h

%changelog
* Thu Dec 24 2026 Pevtsova Elizaveta <eliza.pevts721@yandex.ru> - 0.0.1-alt1
- Initial package