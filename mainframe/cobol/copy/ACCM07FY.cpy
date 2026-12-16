      * ==================================================================
      * COPYBOOK : ACCM07FY - IBERIA1MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM07FY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(10).
           05  ACCM-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCM-INSURED-NAME          PIC X(60).
           05  ACCM-CREATED-BY            PIC X(12).
           05  ACCM-QUANTITY              PIC S9(9) COMP.
           05  ACCM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCM-UPDATED-TS            PIC X(26).
           05  ACCM-VOYAGE-REF            PIC X(16).
           05  ACCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCM-TREATY-REF            PIC X(12).
           05  ACCM-LINE-COUNT            PIC S9(9) COMP.
           05  ACCM-VESSEL-NAME           PIC X(40).
           05  ACCM-CONTACT-EMAIL         PIC X(80).
           05  ACCM-FILLER          PIC X(38).
