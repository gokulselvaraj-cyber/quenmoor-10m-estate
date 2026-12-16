      * ==================================================================
      * COPYBOOK : PERL03B7 - IBERIA LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL03B7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(12).
           05  PERL-VOYAGE-REF            PIC X(16).
           05  PERL-SETTLEMENT-DATE       PIC 9(8).
           05  PERL-SETTLEMENT-DATE-R REDEFINES PERL-SETTLEMENT-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-PRIORITY              PIC S9(9) COMP.
           05  PERL-CREATED-BY            PIC X(12).
           05  PERL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERL-CURRENCY-CODE         PIC X(3).
           05  PERL-APPROVED-FLAG         PIC X.
           05  PERL-EFFECTIVE-DATE        PIC 9(8).
           05  PERL-EFFECTIVE-DATE-R REDEFINES PERL-EFFECTIVE-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERL-FILLER          PIC X(35).
