      * ==================================================================
      * COPYBOOK : DEDM00VV - EMEA MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM00VV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(12).
           05  DEDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDM-VOYAGE-REF            PIC X(16).
           05  DEDM-SETTLEMENT-DATE       PIC 9(8).
           05  DEDM-SETTLEMENT-DATE-R REDEFINES DEDM-SETTLEMENT-DATE.
               10  DEDM-YYYY  PIC 9(4).
               10  DEDM-MM    PIC 99.
               10  DEDM-DD    PIC 99.
           05  DEDM-TREATY-REF            PIC X(12).
           05  DEDM-PRIORITY              PIC S9(9) COMP.
           05  DEDM-REMARKS               PIC X(120).
           05  DEDM-SURVEYOR-REF          PIC X(12).
           05  DEDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDM-CANCELLED-FLAG        PIC X.
           05  DEDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDM-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDM-FILLER          PIC X(35).
