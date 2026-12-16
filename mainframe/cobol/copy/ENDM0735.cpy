      * ==================================================================
      * COPYBOOK : ENDM0735 - NORDIC1MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM0735.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(16).
           05  ENDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-LINE-COUNT            PIC S9(9) COMP.
           05  ENDM-CREATED-BY            PIC X(12).
           05  ENDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDM-INSURED-NAME          PIC X(60).
           05  ENDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-SETTLEMENT-DATE       PIC 9(8).
           05  ENDM-SETTLEMENT-DATE-R REDEFINES ENDM-SETTLEMENT-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-QUANTITY              PIC S9(9) COMP.
           05  ENDM-EFFECTIVE-DATE        PIC 9(8).
           05  ENDM-EFFECTIVE-DATE-R REDEFINES ENDM-EFFECTIVE-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDM-VOYAGE-REF            PIC X(16).
           05  ENDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDM-FILLER          PIC X(33).
