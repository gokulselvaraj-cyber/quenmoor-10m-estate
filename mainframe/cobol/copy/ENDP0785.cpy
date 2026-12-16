      * ==================================================================
      * COPYBOOK : ENDP0785 - IBERIA1PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP0785.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(16).
           05  ENDP-STATUS-CODE           PIC X(3).
           05  ENDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDP-SETTLEMENT-DATE       PIC 9(8).
           05  ENDP-SETTLEMENT-DATE-R REDEFINES ENDP-SETTLEMENT-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-VOYAGE-REF            PIC X(16).
           05  ENDP-APPROVED-FLAG         PIC X.
           05  ENDP-EFFECTIVE-DATE        PIC 9(8).
           05  ENDP-EFFECTIVE-DATE-R REDEFINES ENDP-EFFECTIVE-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-SURVEYOR-REF          PIC X(12).
           05  ENDP-CARGO-CLASS           PIC X(4).
           05  ENDP-UPDATED-TS            PIC X(26).
           05  ENDP-INSURED-NAME          PIC X(60).
           05  ENDP-COUNTRY-CODE          PIC X(2).
           05  ENDP-BROKER-REF            PIC X(14).
           05  ENDP-FILLER          PIC X(21).
