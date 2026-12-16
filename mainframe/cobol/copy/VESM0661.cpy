      * ==================================================================
      * COPYBOOK : VESM0661 - AMER1MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM0661.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(16).
           05  VESM-VOYAGE-REF            PIC X(16).
           05  VESM-PRIORITY              PIC S9(9) COMP.
           05  VESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESM-STATUS-CODE           PIC X(3).
           05  VESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESM-PORT-OF-DISCHARGE     PIC X(5).
           05  VESM-EFFECTIVE-DATE        PIC 9(8).
           05  VESM-EFFECTIVE-DATE-R REDEFINES VESM-EFFECTIVE-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-CREATED-BY            PIC X(12).
           05  VESM-CREATED-TS            PIC X(26).
           05  VESM-TREATY-REF            PIC X(12).
           05  VESM-FILLER          PIC X(17).
