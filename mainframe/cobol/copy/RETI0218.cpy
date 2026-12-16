      * ==================================================================
      * COPYBOOK : RETI0218 - AMER INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI0218.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(10).
           05  RETI-APPROVED-FLAG         PIC X.
           05  RETI-LINE-COUNT            PIC S9(9) COMP.
           05  RETI-CURRENCY-CODE         PIC X(3).
           05  RETI-CREATED-BY            PIC X(12).
           05  RETI-SURVEYOR-REF          PIC X(12).
           05  RETI-CREATED-TS            PIC X(26).
           05  RETI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETI-VESSEL-NAME           PIC X(40).
           05  RETI-CANCELLED-FLAG        PIC X.
           05  RETI-PRIORITY              PIC S9(9) COMP.
           05  RETI-INSURED-NAME          PIC X(60).
           05  RETI-FILLER          PIC X(36).
