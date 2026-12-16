      * ==================================================================
      * COPYBOOK : ENDM04V5 - LEVANT MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM04V5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(16).
           05  ENDM-CANCELLED-FLAG        PIC X.
           05  ENDM-CREATED-TS            PIC X(26).
           05  ENDM-LIEN-FLAG             PIC X.
           05  ENDM-INSURED-NAME          PIC X(60).
           05  ENDM-CREATED-BY            PIC X(12).
           05  ENDM-EFFECTIVE-DATE        PIC 9(8).
           05  ENDM-EFFECTIVE-DATE-R REDEFINES ENDM-EFFECTIVE-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDM-PERIL-CODE            PIC X(4).
           05  ENDM-APPROVED-FLAG         PIC X.
           05  ENDM-LINE-COUNT            PIC S9(9) COMP.
           05  ENDM-BROKER-REF            PIC X(14).
           05  ENDM-QUANTITY              PIC S9(9) COMP.
           05  ENDM-FILLER          PIC X(33).
