      * ==================================================================
      * COPYBOOK : PERL02R7 - NORDIC LIABILITY PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERL02R7.
           05  PERL-REC-TYPE        PIC X(2).
           05  PERL-PERIL-NO              PIC X(12).
           05  PERL-LIABILITY-REF         PIC X(12).
           05  PERL-STATUS-CODE           PIC X(3).
           05  PERL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERL-VESSEL-NAME           PIC X(40).
           05  PERL-SETTLEMENT-DATE       PIC 9(8).
           05  PERL-SETTLEMENT-DATE-R REDEFINES PERL-SETTLEMENT-DATE.
               10  PERL-YYYY  PIC 9(4).
               10  PERL-MM    PIC 99.
               10  PERL-DD    PIC 99.
           05  PERL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PERL-VOYAGE-REF            PIC X(16).
           05  PERL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERL-CONTACT-EMAIL         PIC X(80).
           05  PERL-CURRENCY-CODE         PIC X(3).
           05  PERL-CREATED-BY            PIC X(12).
           05  PERL-COUNTRY-CODE          PIC X(2).
           05  PERL-FILLER          PIC X(35).
