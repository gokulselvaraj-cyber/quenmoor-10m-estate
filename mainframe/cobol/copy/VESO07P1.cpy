      * ==================================================================
      * COPYBOOK : VESO07P1 - IBERIA1OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO07P1.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(12).
           05  VESO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESO-REMARKS               PIC X(120).
           05  VESO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESO-CREATED-TS            PIC X(26).
           05  VESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESO-APPROVED-FLAG         PIC X.
           05  VESO-EXPIRY-DATE           PIC 9(8).
           05  VESO-EXPIRY-DATE-R REDEFINES VESO-EXPIRY-DATE.
               10  VESO-YYYY  PIC 9(4).
               10  VESO-MM    PIC 99.
               10  VESO-DD    PIC 99.
           05  VESO-VESSEL-NAME           PIC X(40).
           05  VESO-FILLER          PIC X(29).
