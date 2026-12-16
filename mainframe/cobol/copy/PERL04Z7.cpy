      * ==================================================================
      * COPYBOOK : PERL04Z7 - LEVANT LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL04Z7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(10).
           05  PERL-SURVEYOR-REF          PIC X(12).
           05  PERL-CREATED-TS            PIC X(26).
           05  PERL-EXPIRY-DATE           PIC 9(8).
           05  PERL-EXPIRY-DATE-R REDEFINES PERL-EXPIRY-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-CONTACT-EMAIL         PIC X(80).
           05  PERL-LIEN-FLAG             PIC X.
           05  PERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERL-EFFECTIVE-DATE        PIC 9(8).
           05  PERL-EFFECTIVE-DATE-R REDEFINES PERL-EFFECTIVE-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERL-PERIL-CODE            PIC X(4).
           05  PERL-FILLER          PIC X(35).
