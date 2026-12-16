      * ==================================================================
      * COPYBOOK : CARI070K - NORDIC1INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI070K.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(16).
           05  CARI-PERIL-CODE            PIC X(4).
           05  CARI-CURRENCY-CODE         PIC X(3).
           05  CARI-CREATED-BY            PIC X(12).
           05  CARI-PORT-OF-DISCHARGE     PIC X(5).
           05  CARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARI-CONTACT-EMAIL         PIC X(80).
           05  CARI-FILLER          PIC X(36).
