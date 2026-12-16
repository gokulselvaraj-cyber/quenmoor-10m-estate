      * ==================================================================
      * COPYBOOK : ENDM05F5 - EMEA1MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM05F5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(16).
           05  ENDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDM-CREATED-TS            PIC X(26).
           05  ENDM-CURRENCY-CODE         PIC X(3).
           05  ENDM-VESSEL-NAME           PIC X(40).
           05  ENDM-INSURED-NAME          PIC X(60).
           05  ENDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-CREATED-BY            PIC X(12).
           05  ENDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDM-PORT-OF-LOADING       PIC X(5).
           05  ENDM-QUANTITY              PIC S9(9) COMP.
           05  ENDM-FILLER          PIC X(33).
