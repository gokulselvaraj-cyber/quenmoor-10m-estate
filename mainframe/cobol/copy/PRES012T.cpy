      * ==================================================================
      * COPYBOOK : PRES012T - EMEA STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES012T.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(10).
           05  PRES-COUNTRY-CODE          PIC X(2).
           05  PRES-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PRES-INSURED-NAME          PIC X(60).
           05  PRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRES-VOYAGE-REF            PIC X(16).
           05  PRES-PORT-OF-DISCHARGE     PIC X(5).
           05  PRES-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PRES-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRES-FILLER          PIC X(21).
