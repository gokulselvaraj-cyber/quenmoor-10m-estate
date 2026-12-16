      * ==================================================================
      * COPYBOOK : VESB035P - IBERIA BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB035P.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(10).
           05  VESB-APPROVED-FLAG         PIC X.
           05  VESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESB-QUANTITY              PIC S9(9) COMP.
           05  VESB-PORT-OF-LOADING       PIC X(5).
           05  VESB-TREATY-REF            PIC X(12).
           05  VESB-EXPIRY-DATE           PIC 9(8).
           05  VESB-EXPIRY-DATE-R REDEFINES VESB-EXPIRY-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-CONTACT-EMAIL         PIC X(80).
           05  VESB-PRIORITY              PIC S9(9) COMP.
           05  VESB-UPDATED-TS            PIC X(26).
           05  VESB-VESSEL-NAME           PIC X(40).
           05  VESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESB-CARGO-CLASS           PIC X(4).
           05  VESB-FILLER          PIC X(29).
