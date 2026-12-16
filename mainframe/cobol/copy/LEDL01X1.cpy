      * ==================================================================
      * COPYBOOK : LEDL01X1 - AMER LIABILITY LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDL01X1.
           05  LEDL-REC-TYPE        PIC X(2).
           05  LEDL-LEDGER-NO             PIC X(12).
           05  LEDL-LIABILITY-REF         PIC X(12).
           05  LEDL-VOYAGE-REF            PIC X(16).
           05  LEDL-CURRENCY-CODE         PIC X(3).
           05  LEDL-PRIORITY              PIC S9(9) COMP.
           05  LEDL-CONTACT-EMAIL         PIC X(80).
           05  LEDL-UPDATED-TS            PIC X(26).
           05  LEDL-LIEN-FLAG             PIC X.
           05  LEDL-PORT-OF-DISCHARGE     PIC X(5).
           05  LEDL-FILLER          PIC X(29).
