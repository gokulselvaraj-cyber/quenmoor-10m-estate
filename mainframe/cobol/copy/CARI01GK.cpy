      * ==================================================================
      * COPYBOOK : CARI01GK - APAC INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI01GK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-PORT-OF-LOADING       PIC X(5).
           05  CARI-LINE-COUNT            PIC S9(9) COMP.
           05  CARI-CURRENCY-CODE         PIC X(3).
           05  CARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-LIEN-FLAG             PIC X.
           05  CARI-PERIL-CODE            PIC X(4).
           05  CARI-INSURED-NAME          PIC X(60).
           05  CARI-CREATED-TS            PIC X(26).
           05  CARI-VOYAGE-REF            PIC X(16).
           05  CARI-FILLER          PIC X(36).
