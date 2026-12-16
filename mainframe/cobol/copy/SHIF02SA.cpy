      * ==================================================================
      * COPYBOOK : SHIF02SA - IBERIA FLEET SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIF02SA.
           05  SHIF-REC-TYPE        PIC X(2).
           05  SHIF-SHIPMENT-NO           PIC X(12).
           05  SHIF-FLEET-REF             PIC X(16).
           05  SHIF-QUANTITY              PIC S9(9) COMP.
           05  SHIF-LINE-COUNT            PIC S9(9) COMP.
           05  SHIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIF-SURVEYOR-REF          PIC X(12).
           05  SHIF-INSURED-NAME          PIC X(60).
           05  SHIF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIF-FILLER          PIC X(26).
