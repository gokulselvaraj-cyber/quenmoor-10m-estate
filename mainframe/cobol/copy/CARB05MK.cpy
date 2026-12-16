      * ==================================================================
      * COPYBOOK : CARB05MK - APAC1BROKER CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARB05MK.
           05  CARB-REC-TYPE        PIC X(2).
           05  CARB-CARRIER-NO            PIC X(12).
           05  CARB-BROKER-REF            PIC X(10).
           05  CARB-LINE-COUNT            PIC S9(9) COMP.
           05  CARB-CURRENCY-CODE         PIC X(3).
           05  CARB-CREATED-BY            PIC X(12).
           05  CARB-CARGO-CLASS           PIC X(4).
           05  CARB-REMARKS               PIC X(120).
           05  CARB-PRIORITY              PIC S9(9) COMP.
           05  CARB-APPROVED-FLAG         PIC X.
           05  CARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARB-STATUS-CODE           PIC X(3).
           05  CARB-CREATED-TS            PIC X(26).
           05  CARB-QUANTITY              PIC S9(9) COMP.
           05  CARB-FILLER          PIC X(36).
