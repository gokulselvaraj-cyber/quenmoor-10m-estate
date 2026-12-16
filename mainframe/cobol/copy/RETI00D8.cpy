      * ==================================================================
      * COPYBOOK : RETI00D8 - INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI00D8.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(10).
           05  RETI-SETTLEMENT-DATE       PIC 9(8).
           05  RETI-SETTLEMENT-DATE-R REDEFINES RETI-SETTLEMENT-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-PORT-OF-DISCHARGE     PIC X(5).
           05  RETI-CONTACT-EMAIL         PIC X(80).
           05  RETI-PORT-OF-LOADING       PIC X(5).
           05  RETI-LIEN-FLAG             PIC X.
           05  RETI-VESSEL-NAME           PIC X(40).
           05  RETI-TREATY-REF            PIC X(12).
           05  RETI-EXPIRY-DATE           PIC 9(8).
           05  RETI-EXPIRY-DATE-R REDEFINES RETI-EXPIRY-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-UPDATED-TS            PIC X(26).
           05  RETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETI-FILLER          PIC X(36).
