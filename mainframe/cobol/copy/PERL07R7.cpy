      * ==================================================================
      * COPYBOOK : PERL07R7 - IBERIA1LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL07R7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(10).
           05  PERL-PRIORITY              PIC S9(9) COMP.
           05  PERL-CARGO-CLASS           PIC X(4).
           05  PERL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERL-CANCELLED-FLAG        PIC X.
           05  PERL-CURRENCY-CODE         PIC X(3).
           05  PERL-LIEN-FLAG             PIC X.
           05  PERL-PERIL-CODE            PIC X(4).
           05  PERL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERL-FILLER          PIC X(35).
