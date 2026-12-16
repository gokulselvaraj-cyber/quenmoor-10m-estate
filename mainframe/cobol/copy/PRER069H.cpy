      * ==================================================================
      * COPYBOOK : PRER069H - AMER1REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER069H.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(16).
           05  PRER-PERIL-CODE            PIC X(4).
           05  PRER-SURVEYOR-REF          PIC X(12).
           05  PRER-CREATED-TS            PIC X(26).
           05  PRER-BROKER-REF            PIC X(14).
           05  PRER-VOYAGE-REF            PIC X(16).
           05  PRER-LIEN-FLAG             PIC X.
           05  PRER-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PRER-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRER-TREATY-REF            PIC X(12).
           05  PRER-FILLER          PIC X(21).
