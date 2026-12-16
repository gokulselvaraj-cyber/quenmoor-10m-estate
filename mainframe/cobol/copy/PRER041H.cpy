      * ==================================================================
      * COPYBOOK : PRER041H - BALTIC REINSURANCE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRER041H.
           05  PRER-REC-TYPE        PIC X(2).
           05  PRER-PREMIUM-NO            PIC X(12).
           05  PRER-REINSURANCE-REF       PIC X(12).
           05  PRER-CREATED-BY            PIC X(12).
           05  PRER-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRER-PERIL-CODE            PIC X(4).
           05  PRER-CREATED-TS            PIC X(26).
           05  PRER-CANCELLED-FLAG        PIC X.
           05  PRER-TREATY-REF            PIC X(12).
           05  PRER-CARGO-CLASS           PIC X(4).
           05  PRER-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRER-LIEN-FLAG             PIC X.
           05  PRER-FILLER          PIC X(21).
