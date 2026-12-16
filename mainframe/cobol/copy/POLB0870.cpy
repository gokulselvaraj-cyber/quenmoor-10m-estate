      * ==================================================================
      * COPYBOOK : POLB0870 - GULF1BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB0870.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(10).
           05  POLB-APPROVED-FLAG         PIC X.
           05  POLB-EXPIRY-DATE           PIC 9(8).
           05  POLB-EXPIRY-DATE-R REDEFINES POLB-EXPIRY-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-LIEN-FLAG             PIC X.
           05  POLB-CONTACT-EMAIL         PIC X(80).
           05  POLB-PRIORITY              PIC S9(9) COMP.
           05  POLB-QUANTITY              PIC S9(9) COMP.
           05  POLB-UPDATED-TS            PIC X(26).
           05  POLB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLB-PERIL-CODE            PIC X(4).
           05  POLB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLB-SETTLEMENT-DATE       PIC 9(8).
           05  POLB-SETTLEMENT-DATE-R REDEFINES POLB-SETTLEMENT-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-COUNTRY-CODE          PIC X(2).
           05  POLB-FILLER          PIC X(28).
