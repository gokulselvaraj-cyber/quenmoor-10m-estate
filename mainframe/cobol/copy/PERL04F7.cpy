      * ==================================================================
      * COPYBOOK : PERL04F7 - BALTIC LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL04F7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(12).
           05  PERL-EFFECTIVE-DATE        PIC 9(8).
           05  PERL-EFFECTIVE-DATE-R REDEFINES PERL-EFFECTIVE-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERL-CARGO-CLASS           PIC X(4).
           05  PERL-REMARKS               PIC X(120).
           05  PERL-CREATED-BY            PIC X(12).
           05  PERL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERL-PORT-OF-LOADING       PIC X(5).
           05  PERL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERL-STATUS-CODE           PIC X(3).
           05  PERL-PERIL-CODE            PIC X(4).
           05  PERL-VESSEL-NAME           PIC X(40).
           05  PERL-FILLER          PIC X(35).
