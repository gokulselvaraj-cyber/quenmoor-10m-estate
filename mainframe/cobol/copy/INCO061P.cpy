      * ==================================================================
      * COPYBOOK : INCO061P - APAC1OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO061P.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(16).
           05  INCO-EXPIRY-DATE           PIC 9(8).
           05  INCO-EXPIRY-DATE-R REDEFINES INCO-EXPIRY-DATE.
               10  INCO-YYYY  PIC 9(4).
               10  INCO-MM    PIC 99.
               10  INCO-DD    PIC 99.
           05  INCO-LIEN-FLAG             PIC X.
           05  INCO-PERIL-CODE            PIC X(4).
           05  INCO-SETTLEMENT-DATE       PIC 9(8).
           05  INCO-SETTLEMENT-DATE-R REDEFINES INCO-SETTLEMENT-DATE.
               10  INCO-YYYY  PIC 9(4).
               10  INCO-MM    PIC 99.
               10  INCO-DD    PIC 99.
           05  INCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCO-CONTACT-EMAIL         PIC X(80).
           05  INCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCO-CREATED-BY            PIC X(12).
           05  INCO-QUANTITY              PIC S9(9) COMP.
           05  INCO-INSURED-NAME          PIC X(60).
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-FILLER          PIC X(29).
