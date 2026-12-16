      * ==================================================================
      * COPYBOOK : CARB02AK - NORDIC BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB02AK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(12).
           05  CARB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARB-CANCELLED-FLAG        PIC X.
           05  CARB-COUNTRY-CODE          PIC X(2).
           05  CARB-TREATY-REF            PIC X(12).
           05  CARB-QUANTITY              PIC S9(9) COMP.
           05  CARB-CREATED-BY            PIC X(12).
           05  CARB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARB-FILLER          PIC X(36).
