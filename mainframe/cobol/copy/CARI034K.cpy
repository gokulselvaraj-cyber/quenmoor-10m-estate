      * ==================================================================
      * COPYBOOK : CARI034K - IBERIA INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI034K.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-QUANTITY              PIC S9(9) COMP.
           05  CARI-PRIORITY              PIC S9(9) COMP.
           05  CARI-PORT-OF-LOADING       PIC X(5).
           05  CARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-VESSEL-NAME           PIC X(40).
           05  CARI-APPROVED-FLAG         PIC X.
           05  CARI-LINE-COUNT            PIC S9(9) COMP.
           05  CARI-FILLER          PIC X(36).
