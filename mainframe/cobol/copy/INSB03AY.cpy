      * ==================================================================
      * COPYBOOK : INSB03AY - IBERIA BROKER INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB03AY.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSPECTION-NO         PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-SETTLEMENT-DATE       PIC 9(8).
           05  INSB-SETTLEMENT-DATE-R REDEFINES INSB-SETTLEMENT-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSB-PORT-OF-DISCHARGE     PIC X(5).
           05  INSB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSB-REMARKS               PIC X(120).
           05  INSB-QUANTITY              PIC S9(9) COMP.
           05  INSB-FILLER          PIC X(26).
