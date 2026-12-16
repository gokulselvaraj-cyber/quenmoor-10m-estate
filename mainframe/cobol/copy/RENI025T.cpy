      * ==================================================================
      * COPYBOOK : RENI025T - AMER INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI025T.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(10).
           05  RENI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENI-INSURED-NAME          PIC X(60).
           05  RENI-PORT-OF-LOADING       PIC X(5).
           05  RENI-VESSEL-NAME           PIC X(40).
           05  RENI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENI-UPDATED-TS            PIC X(26).
           05  RENI-VOYAGE-REF            PIC X(16).
           05  RENI-PORT-OF-DISCHARGE     PIC X(5).
           05  RENI-CREATED-BY            PIC X(12).
           05  RENI-COUNTRY-CODE          PIC X(2).
           05  RENI-EXPIRY-DATE           PIC 9(8).
           05  RENI-EXPIRY-DATE-R REDEFINES RENI-EXPIRY-DATE.
               10  RENI-YYYY  PIC 9(4).
               10  RENI-MM    PIC 99.
               10  RENI-DD    PIC 99.
           05  RENI-FILLER          PIC X(33).
