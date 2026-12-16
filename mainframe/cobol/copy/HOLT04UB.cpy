      * ==================================================================
      * COPYBOOK : HOLT04UB - LEVANT TRANSIT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLT04UB.
           05  HOLT-REC-TYPE        PIC X(2).
           05  HOLT-HOLD-NO               PIC X(12).
           05  HOLT-TRANSIT-REF           PIC X(10).
           05  HOLT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-PRIORITY              PIC S9(9) COMP.
           05  HOLT-LINE-COUNT            PIC S9(9) COMP.
           05  HOLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLT-APPROVED-FLAG         PIC X.
           05  HOLT-UPDATED-TS            PIC X(26).
           05  HOLT-CREATED-TS            PIC X(26).
           05  HOLT-FILLER          PIC X(27).
