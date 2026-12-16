      * ==================================================================
      * COPYBOOK : ENDM03R5 - GULF MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM03R5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(12).
           05  ENDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDM-EXPIRY-DATE           PIC 9(8).
           05  ENDM-EXPIRY-DATE-R REDEFINES ENDM-EXPIRY-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-QUANTITY              PIC S9(9) COMP.
           05  ENDM-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDM-CANCELLED-FLAG        PIC X.
           05  ENDM-CONTACT-EMAIL         PIC X(80).
           05  ENDM-FILLER          PIC X(33).
