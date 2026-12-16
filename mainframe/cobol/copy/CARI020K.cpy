      * ==================================================================
      * COPYBOOK : CARI020K - AMER INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI020K.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(12).
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-CARGO-CLASS           PIC X(4).
           05  CARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARI-PORT-OF-DISCHARGE     PIC X(5).
           05  CARI-CREATED-TS            PIC X(26).
           05  CARI-BROKER-REF            PIC X(14).
           05  CARI-CURRENCY-CODE         PIC X(3).
           05  CARI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-UPDATED-TS            PIC X(26).
           05  CARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARI-APPROVED-FLAG         PIC X.
           05  CARI-PORT-OF-LOADING       PIC X(5).
           05  CARI-FILLER          PIC X(36).
