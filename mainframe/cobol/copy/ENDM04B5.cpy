      * ==================================================================
      * COPYBOOK : ENDM04B5 - BALTIC MARINE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDM04B5.
           05  ENDM-REC-TYPE        PIC X(2).
           05  ENDM-ENDORSEMENT-NO        PIC X(12).
           05  ENDM-MARINE-REF            PIC X(10).
           05  ENDM-REMARKS               PIC X(120).
           05  ENDM-EXPIRY-DATE           PIC 9(8).
           05  ENDM-EXPIRY-DATE-R REDEFINES ENDM-EXPIRY-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-CREATED-BY            PIC X(12).
           05  ENDM-SURVEYOR-REF          PIC X(12).
           05  ENDM-PORT-OF-LOADING       PIC X(5).
           05  ENDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDM-SETTLEMENT-DATE       PIC 9(8).
           05  ENDM-SETTLEMENT-DATE-R REDEFINES ENDM-SETTLEMENT-DATE.
               10  ENDM-YYYY  PIC 9(4).
               10  ENDM-MM    PIC 99.
               10  ENDM-DD    PIC 99.
           05  ENDM-UPDATED-TS            PIC X(26).
           05  ENDM-VOYAGE-REF            PIC X(16).
           05  ENDM-STATUS-CODE           PIC X(3).
           05  ENDM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDM-CARGO-CLASS           PIC X(4).
           05  ENDM-FILLER          PIC X(33).
