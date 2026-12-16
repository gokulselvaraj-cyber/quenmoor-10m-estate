      * ==================================================================
      * COPYBOOK : CARI084K - GULF1INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI084K.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-APPROVED-FLAG         PIC X.
           05  CARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-EXPIRY-DATE           PIC 9(8).
           05  CARI-EXPIRY-DATE-R REDEFINES CARI-EXPIRY-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-SETTLEMENT-DATE       PIC 9(8).
           05  CARI-SETTLEMENT-DATE-R REDEFINES CARI-SETTLEMENT-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-CARGO-CLASS           PIC X(4).
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARI-FILLER          PIC X(36).
