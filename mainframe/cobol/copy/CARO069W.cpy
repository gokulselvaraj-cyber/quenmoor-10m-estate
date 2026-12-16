      * ==================================================================
      * COPYBOOK : CARO069W - AMER1OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO069W.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(12).
           05  CARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARO-SETTLEMENT-DATE       PIC 9(8).
           05  CARO-SETTLEMENT-DATE-R REDEFINES CARO-SETTLEMENT-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-CONTACT-EMAIL         PIC X(80).
           05  CARO-REMARKS               PIC X(120).
           05  CARO-SURVEYOR-REF          PIC X(12).
           05  CARO-STATUS-CODE           PIC X(3).
           05  CARO-VOYAGE-REF            PIC X(16).
           05  CARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARO-CREATED-TS            PIC X(26).
           05  CARO-PORT-OF-DISCHARGE     PIC X(5).
           05  CARO-EXPIRY-DATE           PIC 9(8).
           05  CARO-EXPIRY-DATE-R REDEFINES CARO-EXPIRY-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-FILLER          PIC X(36).
