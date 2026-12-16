      * ==================================================================
      * COPYBOOK : ENDM06J5 - AMER1MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM06J5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(10).
           05  ENDM-APPROVED-FLAG         PIC X.
           05  ENDM-CREATED-TS            PIC X(26).
           05  ENDM-CANCELLED-FLAG        PIC X.
           05  ENDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDM-TREATY-REF            PIC X(12).
           05  ENDM-VESSEL-NAME           PIC X(40).
           05  ENDM-UPDATED-TS            PIC X(26).
           05  ENDM-CURRENCY-CODE         PIC X(3).
           05  ENDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-FILLER          PIC X(33).
