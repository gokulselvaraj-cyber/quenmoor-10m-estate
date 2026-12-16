      * ==================================================================
      * COPYBOOK : PERL0277 - AMER LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL0277.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(12).
           05  PERL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERL-SETTLEMENT-DATE       PIC 9(8).
           05  PERL-SETTLEMENT-DATE-R REDEFINES PERL-SETTLEMENT-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-VOYAGE-REF            PIC X(16).
           05  PERL-QUANTITY              PIC S9(9) COMP.
           05  PERL-CREATED-TS            PIC X(26).
           05  PERL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERL-SURVEYOR-REF          PIC X(12).
           05  PERL-PORT-OF-DISCHARGE     PIC X(5).
           05  PERL-PERIL-CODE            PIC X(4).
           05  PERL-FILLER          PIC X(35).
