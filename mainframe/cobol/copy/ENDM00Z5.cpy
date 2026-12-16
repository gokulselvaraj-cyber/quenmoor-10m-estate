      * ==================================================================
      * COPYBOOK : ENDM00Z5 - EMEA MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM00Z5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(16).
           05  ENDM-TREATY-REF            PIC X(12).
           05  ENDM-LIEN-FLAG             PIC X.
           05  ENDM-SURVEYOR-REF          PIC X(12).
           05  ENDM-APPROVED-FLAG         PIC X.
           05  ENDM-QUANTITY              PIC S9(9) COMP.
           05  ENDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDM-COUNTRY-CODE          PIC X(2).
           05  ENDM-VOYAGE-REF            PIC X(16).
           05  ENDM-CANCELLED-FLAG        PIC X.
           05  ENDM-REMARKS               PIC X(120).
           05  ENDM-SETTLEMENT-DATE       PIC 9(8).
           05  ENDM-SETTLEMENT-DATE-R REDEFINES ENDM-SETTLEMENT-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-FILLER          PIC X(33).
