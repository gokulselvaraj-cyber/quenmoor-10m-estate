      * ==================================================================
      * COPYBOOK : CARI00WK - EMEA INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI00WK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-CURRENCY-CODE         PIC X(3).
           05  CARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-EXPIRY-DATE           PIC 9(8).
           05  CARI-EXPIRY-DATE-R REDEFINES CARI-EXPIRY-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-PORT-OF-DISCHARGE     PIC X(5).
           05  CARI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARI-CREATED-TS            PIC X(26).
           05  CARI-INSURED-NAME          PIC X(60).
           05  CARI-VOYAGE-REF            PIC X(16).
           05  CARI-EFFECTIVE-DATE        PIC 9(8).
           05  CARI-EFFECTIVE-DATE-R REDEFINES CARI-EFFECTIVE-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-FILLER          PIC X(36).
