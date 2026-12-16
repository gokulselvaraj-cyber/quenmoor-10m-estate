      * ==================================================================
      * COPYBOOK : PERL0777 - NORDIC1LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL0777.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(12).
           05  PERL-SETTLEMENT-DATE       PIC 9(8).
           05  PERL-SETTLEMENT-DATE-R REDEFINES PERL-SETTLEMENT-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-CREATED-BY            PIC X(12).
           05  PERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERL-PERIL-CODE            PIC X(4).
           05  PERL-LINE-COUNT            PIC S9(9) COMP.
           05  PERL-REMARKS               PIC X(120).
           05  PERL-PRIORITY              PIC S9(9) COMP.
           05  PERL-PORT-OF-LOADING       PIC X(5).
           05  PERL-EXPIRY-DATE           PIC 9(8).
           05  PERL-EXPIRY-DATE-R REDEFINES PERL-EXPIRY-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-INSURED-NAME          PIC X(60).
           05  PERL-QUANTITY              PIC S9(9) COMP.
           05  PERL-FILLER          PIC X(35).
