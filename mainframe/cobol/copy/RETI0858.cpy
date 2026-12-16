      * ==================================================================
      * COPYBOOK : RETI0858 - GULF1INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI0858.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(16).
           05  RETI-EXPIRY-DATE           PIC 9(8).
           05  RETI-EXPIRY-DATE-R REDEFINES RETI-EXPIRY-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-CANCELLED-FLAG        PIC X.
           05  RETI-REMARKS               PIC X(120).
           05  RETI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETI-TREATY-REF            PIC X(12).
           05  RETI-VOYAGE-REF            PIC X(16).
           05  RETI-PORT-OF-DISCHARGE     PIC X(5).
           05  RETI-FILLER          PIC X(36).
