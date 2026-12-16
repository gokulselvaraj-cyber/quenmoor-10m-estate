      * ==================================================================
      * COPYBOOK : ENDP0285 - NORDIC PROJECT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDP0285.
           05  ENDP-REC-TYPE        PIC X(2).
           05  ENDP-ENDORSEMENT-NO        PIC X(12).
           05  ENDP-PROJECT-REF           PIC X(12).
           05  ENDP-EFFECTIVE-DATE        PIC 9(8).
           05  ENDP-EFFECTIVE-DATE-R REDEFINES ENDP-EFFECTIVE-DATE.
               10  ENDP-YYYY  PIC 9(4).
               10  ENDP-MM    PIC 99.
               10  ENDP-DD    PIC 99.
           05  ENDP-REMARKS               PIC X(120).
           05  ENDP-LINE-COUNT            PIC S9(9) COMP.
           05  ENDP-CREATED-TS            PIC X(26).
           05  ENDP-CURRENCY-CODE         PIC X(3).
           05  ENDP-VOYAGE-REF            PIC X(16).
           05  ENDP-VESSEL-NAME           PIC X(40).
           05  ENDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDP-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDP-BROKER-REF            PIC X(14).
           05  ENDP-CANCELLED-FLAG        PIC X.
           05  ENDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDP-FILLER          PIC X(21).
