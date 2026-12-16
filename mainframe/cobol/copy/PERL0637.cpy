      * ==================================================================
      * COPYBOOK : PERL0637 - APAC1LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL0637.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(10).
           05  PERL-CREATED-BY            PIC X(12).
           05  PERL-CARGO-CLASS           PIC X(4).
           05  PERL-PORT-OF-DISCHARGE     PIC X(5).
           05  PERL-PRIORITY              PIC S9(9) COMP.
           05  PERL-PERIL-CODE            PIC X(4).
           05  PERL-SURVEYOR-REF          PIC X(12).
           05  PERL-REMARKS               PIC X(120).
           05  PERL-VOYAGE-REF            PIC X(16).
           05  PERL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERL-CREATED-TS            PIC X(26).
           05  PERL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERL-FILLER          PIC X(35).
