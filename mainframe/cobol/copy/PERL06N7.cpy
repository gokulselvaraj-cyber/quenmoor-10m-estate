      * ==================================================================
      * COPYBOOK : PERL06N7 - AMER1LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL06N7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(10).
           05  PERL-CARGO-CLASS           PIC X(4).
           05  PERL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERL-LIEN-FLAG             PIC X.
           05  PERL-CREATED-TS            PIC X(26).
           05  PERL-REMARKS               PIC X(120).
           05  PERL-LINE-COUNT            PIC S9(9) COMP.
           05  PERL-EXPIRY-DATE           PIC 9(8).
           05  PERL-EXPIRY-DATE-R REDEFINES PERL-EXPIRY-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-COUNTRY-CODE          PIC X(2).
           05  PERL-STATUS-CODE           PIC X(3).
           05  PERL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERL-VESSEL-NAME           PIC X(40).
           05  PERL-FILLER          PIC X(35).
