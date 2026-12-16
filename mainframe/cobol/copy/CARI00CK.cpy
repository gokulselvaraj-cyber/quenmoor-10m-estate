      * ==================================================================
      * COPYBOOK : CARI00CK - INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI00CK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(12).
           05  CARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARI-PRIORITY              PIC S9(9) COMP.
           05  CARI-VOYAGE-REF            PIC X(16).
           05  CARI-CONTACT-EMAIL         PIC X(80).
           05  CARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARI-UPDATED-TS            PIC X(26).
           05  CARI-STATUS-CODE           PIC X(3).
           05  CARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARI-CANCELLED-FLAG        PIC X.
           05  CARI-FILLER          PIC X(36).
