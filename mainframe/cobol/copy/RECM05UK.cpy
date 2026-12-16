      * ==================================================================
      * COPYBOOK : RECM05UK - APAC1MARINE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM05UK.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECOVERY-NO           PIC X(12).
           05  RECM-MARINE-REF            PIC X(12).
           05  RECM-EFFECTIVE-DATE        PIC 9(8).
           05  RECM-EFFECTIVE-DATE-R REDEFINES RECM-EFFECTIVE-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-LIEN-FLAG             PIC X.
           05  RECM-CREATED-TS            PIC X(26).
           05  RECM-PORT-OF-DISCHARGE     PIC X(5).
           05  RECM-EXPIRY-DATE           PIC 9(8).
           05  RECM-EXPIRY-DATE-R REDEFINES RECM-EXPIRY-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-VESSEL-NAME           PIC X(40).
           05  RECM-UPDATED-TS            PIC X(26).
           05  RECM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECM-CONTACT-EMAIL         PIC X(80).
           05  RECM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECM-LINE-COUNT            PIC S9(9) COMP.
           05  RECM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECM-FILLER          PIC X(36).
