      * ==================================================================
      * COPYBOOK : VESB021P - AMER BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB021P.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(12).
           05  VESB-SETTLEMENT-DATE       PIC 9(8).
           05  VESB-SETTLEMENT-DATE-R REDEFINES VESB-SETTLEMENT-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESB-INSURED-NAME          PIC X(60).
           05  VESB-PERIL-CODE            PIC X(4).
           05  VESB-VESSEL-NAME           PIC X(40).
           05  VESB-QUANTITY              PIC S9(9) COMP.
           05  VESB-COUNTRY-CODE          PIC X(2).
           05  VESB-EXPIRY-DATE           PIC 9(8).
           05  VESB-EXPIRY-DATE-R REDEFINES VESB-EXPIRY-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-STATUS-CODE           PIC X(3).
           05  VESB-LIEN-FLAG             PIC X.
           05  VESB-FILLER          PIC X(29).
