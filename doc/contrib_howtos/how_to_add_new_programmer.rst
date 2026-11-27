===========================
How to add a new programmer
===========================

If you plan to add a new programmer, firstly double-check that
none of the existing programmers works for you.

Important: Which programmers are not accepted
=============================================

A new programmer will not be accepted if it is:

#. for hardware that is superseded: a newer or cheaper device that is already
   supported does the same job, so the old one is only of collector interest
   (being still available on marketplaces does not change that)
#. for hardware that is too old: we definitely draw a hard line if it had end of life,
   or effective end of life before flashrom project started (count this from Jan 2002)
#. dependent on closed source components such as proprietary drivers,
   libraries or firmware blobs, that users cannot build from source
#. only partially working, for example if it cannot probe, read, erase and write
   reliably, or needs hacks to avoid breaking other programmers
#. without an author who has the hardware to test it and who commits to maintaining it

Every programmer requires a maintenance effort for many years.

We would rather not add into the tree something that nobody can test or fix.

If in doubt whether your hardware qualifies, ask before writing code:
start a thread on the mailing list, or join the real-time channel :doc:`/contact`.

Checklist what to add
=====================

To add a new programmer, you will need to create a commit, test it, and send it for review.

If this is the first time you contribute to flashrom, please read carefully the :doc:`/dev_guide/development_guide`,
and set up your local dev environment.

There are several places to update, all these need to be included in the patch which adds the programmer:

#. Source code in ``programmers/`` directory

#. Test for it in ``tests/`` directory

   #. we aim to have tests for all new programmers that have been added
      since the time flashrom has tests (old programmers might not have one)
   #. this involves 3 files in ``tests/`` directory:
      source code of new test, and registering it in ``tests/tests.c``, ``tests/tests.h``
   #. check that your new test runs together with other tests

#. Build system

   #. ``meson.build``
   #. ``meson_options.txt``
   #. check that new programmer builds and enabled when the option enabled, and does not build when it's disabled

#. ``test_build.sh`` - jenkins runs this script

#. Header ``include/programmer.h``

#. Table ``programmer_table.c``

#. Documentation

   #. manpage :doc:`/classic_cli_manpage`
   #. recent development doc :doc:`/release_notes/devel`

#. Testing information

   #. test all operations with new programmer
   #. add testing info to the commit message

#. Will you take the responsibility to be a maintainer for your new programmer?
   The responsibility is only your programmer, not everything that is happening on flashrom.

   #. the preference is, of course, for the authors to be the maintainers of their programmer
   #. you will care that the programmer is in good working condition, especially testing before the release
   #. relevant document: :doc:`/about_flashrom/team`
   #. this means adding yourself to ``MAINTAINERS`` file
