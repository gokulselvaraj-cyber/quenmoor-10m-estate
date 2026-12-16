      * ==================================================================
      * COPYBOOK : ENDM05Z5 - APAC1MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM05Z5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(10).
           05  ENDM-LIEN-FLAG             PIC X.
           05  ENDM-CANCELLED-FLAG        PIC X.
           05  ENDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDM-CONTACT-EMAIL         PIC X(80).
           05  ENDM-SURVEYOR-REF          PIC X(12).
           05  ENDM-SETTLEMENT-DATE       PIC 9(8).
           05  ENDM-SETTLEMENT-DATE-R REDEFINES ENDM-SETTLEMENT-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-CREATED-TS            PIC X(26).
           05  ENDM-EFFECTIVE-DATE        PIC 9(8).
           05  ENDM-EFFECTIVE-DATE-R REDEFINES ENDM-EFFECTIVE-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDM-APPROVED-FLAG         PIC X.
           05  ENDM-FILLER          PIC X(33).
