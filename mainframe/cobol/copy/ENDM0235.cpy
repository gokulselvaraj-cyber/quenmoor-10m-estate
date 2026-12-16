      * ==================================================================
      * COPYBOOK : ENDM0235 - AMER MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM0235.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(16).
           05  ENDM-VOYAGE-REF            PIC X(16).
           05  ENDM-EFFECTIVE-DATE        PIC 9(8).
           05  ENDM-EFFECTIVE-DATE-R REDEFINES ENDM-EFFECTIVE-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-BROKER-REF            PIC X(14).
           05  ENDM-REMARKS               PIC X(120).
           05  ENDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDM-CANCELLED-FLAG        PIC X.
           05  ENDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDM-CARGO-CLASS           PIC X(4).
           05  ENDM-SURVEYOR-REF          PIC X(12).
           05  ENDM-FILLER          PIC X(33).
