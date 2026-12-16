      * ==================================================================
      * COPYBOOK : VESF023D - AMER FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF023D.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(12).
           05  VESF-CANCELLED-FLAG        PIC X.
           05  VESF-INSURED-NAME          PIC X(60).
           05  VESF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESF-CREATED-TS            PIC X(26).
           05  VESF-PRIORITY              PIC S9(9) COMP.
           05  VESF-UPDATED-TS            PIC X(26).
           05  VESF-CREATED-BY            PIC X(12).
           05  VESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESF-REMARKS               PIC X(120).
           05  VESF-QUANTITY              PIC S9(9) COMP.
           05  VESF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESF-FILLER          PIC X(17).
