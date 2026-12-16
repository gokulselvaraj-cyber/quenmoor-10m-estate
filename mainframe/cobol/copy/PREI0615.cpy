      * ==================================================================
      * COPYBOOK : PREI0615 - APAC1INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI0615.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(10).
           05  PREI-UPDATED-TS            PIC X(26).
           05  PREI-CARGO-CLASS           PIC X(4).
           05  PREI-STATUS-CODE           PIC X(3).
           05  PREI-PORT-OF-DISCHARGE     PIC X(5).
           05  PREI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREI-INSURED-NAME          PIC X(60).
           05  PREI-CREATED-TS            PIC X(26).
           05  PREI-LIEN-FLAG             PIC X.
           05  PREI-FILLER          PIC X(33).
