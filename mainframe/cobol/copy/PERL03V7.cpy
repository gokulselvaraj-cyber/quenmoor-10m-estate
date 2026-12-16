      * ==================================================================
      * COPYBOOK : PERL03V7 - GULF LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL03V7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(10).
           05  PERL-QUANTITY              PIC S9(9) COMP.
           05  PERL-TREATY-REF            PIC X(12).
           05  PERL-CANCELLED-FLAG        PIC X.
           05  PERL-INSURED-NAME          PIC X(60).
           05  PERL-SURVEYOR-REF          PIC X(12).
           05  PERL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERL-VESSEL-NAME           PIC X(40).
           05  PERL-CONTACT-EMAIL         PIC X(80).
           05  PERL-FILLER          PIC X(35).
