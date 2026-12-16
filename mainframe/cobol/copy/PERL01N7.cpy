      * ==================================================================
      * COPYBOOK : PERL01N7 - APAC LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL01N7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(16).
           05  PERL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERL-SURVEYOR-REF          PIC X(12).
           05  PERL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERL-APPROVED-FLAG         PIC X.
           05  PERL-PORT-OF-LOADING       PIC X(5).
           05  PERL-LIEN-FLAG             PIC X.
           05  PERL-INSURED-NAME          PIC X(60).
           05  PERL-EXPIRY-DATE           PIC 9(8).
           05  PERL-EXPIRY-DATE-R REDEFINES PERL-EXPIRY-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-VESSEL-NAME           PIC X(40).
           05  PERL-PRIORITY              PIC S9(9) COMP.
           05  PERL-CONTACT-EMAIL         PIC X(80).
           05  PERL-UPDATED-TS            PIC X(26).
           05  PERL-FILLER          PIC X(35).
