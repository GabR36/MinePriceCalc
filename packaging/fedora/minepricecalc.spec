Name:           minepricecalc
Version:        1.0.0
Release:        1%{?dist}
Summary:        Production cost calculator for Minecraft items
License:        GPL-3.0-or-later
URL:            https://github.com/GabR36/MinePriceCalc
Source0:        %{name}-%{version}.tar.gz

BuildRequires:  cmake >= 3.16
BuildRequires:  gcc-c++
BuildRequires:  qt6-qtbase-devel
BuildRequires:  desktop-file-utils
Requires:       qt6-qtbase
Requires:       qt6-qtbase-gui
Requires:       hicolor-icon-theme

%description
Records Minecraft farming/crafting sessions, calculates the production cost
of each item using proportional allocation, and compares it with market
prices to identify what is worth selling.

%prep
%autosetup

%build
%cmake -DCMAKE_BUILD_TYPE=Release
%cmake_build

%install
%cmake_install
# %%license abaixo instala o LICENSE no lugar certo
rm -f %{buildroot}%{_datadir}/licenses/%{name}/LICENSE

%check
desktop-file-validate %{buildroot}%{_datadir}/applications/%{name}.desktop

%files
%license LICENSE
%doc README.md
%{_bindir}/%{name}
%{_datadir}/applications/%{name}.desktop
%{_datadir}/icons/hicolor/scalable/apps/%{name}.svg
%{_datadir}/icons/hicolor/256x256/apps/%{name}.png

%changelog
* Thu Dec 10 2026 MinePriceCalc - 1.0.0-1
- First package
