      * ==================================================================
      * COPYBOOK : CANT02AU - NORDIC TRANSIT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANT02AU.
           05  CANT-REC-TYPE        PIC X(2).
           05  CANT-CANCELLATION-NO       PIC X(12).
           05  CANT-TRANSIT-REF           PIC X(10).
           05  CANT-INSURED-NAME          PIC X(60).
           05  CANT-VESSEL-NAME           PIC X(40).
           05  CANT-STATUS-CODE           PIC X(3).
           05  CANT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANT-UPDATED-TS            PIC X(26).
           05  CANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANT-SURVEYOR-REF          PIC X(12).
           05  CANT-QUANTITY              PIC S9(9) COMP.
           05  CANT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANT-LINE-COUNT            PIC S9(9) COMP.
           05  CANT-CARGO-CLASS           PIC X(4).
           05  CANT-FILLER          PIC X(22).
