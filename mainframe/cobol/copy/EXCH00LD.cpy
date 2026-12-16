      * ==================================================================
      * COPYBOOK : EXCH00LD - EMEA HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH00LD.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCH-VOYAGE-REF            PIC X(16).
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-LINE-COUNT            PIC S9(9) COMP.
           05  EXCH-EXPIRY-DATE           PIC 9(8).
           05  EXCH-EXPIRY-DATE-R REDEFINES EXCH-EXPIRY-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-PRIORITY              PIC S9(9) COMP.
           05  EXCH-UPDATED-TS            PIC X(26).
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(17).
