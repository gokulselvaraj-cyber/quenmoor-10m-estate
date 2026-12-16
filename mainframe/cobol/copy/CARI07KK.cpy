      * ==================================================================
      * COPYBOOK : CARI07KK - IBERIA1INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI07KK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-STATUS-CODE           PIC X(3).
           05  CARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARI-PRIORITY              PIC S9(9) COMP.
           05  CARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARI-SETTLEMENT-DATE       PIC 9(8).
           05  CARI-SETTLEMENT-DATE-R REDEFINES CARI-SETTLEMENT-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARI-BROKER-REF            PIC X(14).
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-CREATED-TS            PIC X(26).
           05  CARI-FILLER          PIC X(36).
