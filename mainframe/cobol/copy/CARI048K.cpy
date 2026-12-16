      * ==================================================================
      * COPYBOOK : CARI048K - BALTIC INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI048K.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(12).
           05  CARI-COUNTRY-CODE          PIC X(2).
           05  CARI-LIEN-FLAG             PIC X.
           05  CARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARI-BROKER-REF            PIC X(14).
           05  CARI-CREATED-TS            PIC X(26).
           05  CARI-VESSEL-NAME           PIC X(40).
           05  CARI-CONTACT-EMAIL         PIC X(80).
           05  CARI-CARGO-CLASS           PIC X(4).
           05  CARI-VOYAGE-REF            PIC X(16).
           05  CARI-LINE-COUNT            PIC S9(9) COMP.
           05  CARI-INSURED-NAME          PIC X(60).
           05  CARI-FILLER          PIC X(36).
