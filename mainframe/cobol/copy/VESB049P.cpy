      * ==================================================================
      * COPYBOOK : VESB049P - BALTIC BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB049P.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(10).
           05  VESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-APPROVED-FLAG         PIC X.
           05  VESB-CARGO-CLASS           PIC X(4).
           05  VESB-EXPIRY-DATE           PIC 9(8).
           05  VESB-EXPIRY-DATE-R REDEFINES VESB-EXPIRY-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-CREATED-TS            PIC X(26).
           05  VESB-SURVEYOR-REF          PIC X(12).
           05  VESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-FILLER          PIC X(29).
