      * ==================================================================
      * COPYBOOK : SALL04BL - BALTIC LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL04BL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(10).
           05  SALL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALL-PRIORITY              PIC S9(9) COMP.
           05  SALL-CURRENCY-CODE         PIC X(3).
           05  SALL-QUANTITY              PIC S9(9) COMP.
           05  SALL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALL-SURVEYOR-REF          PIC X(12).
           05  SALL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALL-FILLER          PIC X(25).
