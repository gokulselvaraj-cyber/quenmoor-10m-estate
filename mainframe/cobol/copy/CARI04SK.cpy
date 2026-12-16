      * ==================================================================
      * COPYBOOK : CARI04SK - LEVANT INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI04SK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-STATUS-CODE           PIC X(3).
           05  CARI-COUNTRY-CODE          PIC X(2).
           05  CARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-CURRENCY-CODE         PIC X(3).
           05  CARI-LIEN-FLAG             PIC X.
           05  CARI-FILLER          PIC X(36).
