      * ==================================================================
      * COPYBOOK : PERL00J7 - LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL00J7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(16).
           05  PERL-TREATY-REF            PIC X(12).
           05  PERL-CONTACT-EMAIL         PIC X(80).
           05  PERL-REMARKS               PIC X(120).
           05  PERL-PRIORITY              PIC S9(9) COMP.
           05  PERL-STATUS-CODE           PIC X(3).
           05  PERL-INSURED-NAME          PIC X(60).
           05  PERL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERL-LINE-COUNT            PIC S9(9) COMP.
           05  PERL-APPROVED-FLAG         PIC X.
           05  PERL-FILLER          PIC X(35).
