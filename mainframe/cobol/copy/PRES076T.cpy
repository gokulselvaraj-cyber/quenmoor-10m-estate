      * ==================================================================
      * COPYBOOK : PRES076T - NORDIC1STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES076T.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(10).
           05  PRES-TREATY-REF            PIC X(12).
           05  PRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-CURRENCY-CODE         PIC X(3).
           05  PRES-UPDATED-TS            PIC X(26).
           05  PRES-CREATED-BY            PIC X(12).
           05  PRES-LIEN-FLAG             PIC X.
           05  PRES-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PRES-VESSEL-NAME           PIC X(40).
           05  PRES-CARGO-CLASS           PIC X(4).
           05  PRES-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PRES-STATUS-CODE           PIC X(3).
           05  PRES-PORT-OF-DISCHARGE     PIC X(5).
           05  PRES-FILLER          PIC X(21).
