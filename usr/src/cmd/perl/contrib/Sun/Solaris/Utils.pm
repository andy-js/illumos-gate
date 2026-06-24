#
# Copyright 2025 illumos-gate macOS port contributors.
# Use is subject to license terms.
#
# Stub Sun::Solaris::Utils for macOS cross-builds.
# Provides no-op implementations of i18n functions used during
# the build process (e.g., mkmsg in cmd/auditrecord).
#
package Sun::Solaris::Utils;

use strict;
use Exporter;
use vars qw($VERSION @ISA @EXPORT_OK);

$VERSION = '1.3';
@ISA = qw(Exporter);
@EXPORT_OK = qw(gmatch gettext textdomain bindtextdomain dcgettext dgettext);

sub gettext      { return $_[0]; }
sub dgettext     { return $_[1]; }
sub dcgettext    { return $_[1]; }
sub textdomain   { return $_[0]; }
sub bindtextdomain { return $_[1]; }
sub gmatch       { return ($_[0] =~ /^$_[1]$/) ? 1 : 0; }

1;
