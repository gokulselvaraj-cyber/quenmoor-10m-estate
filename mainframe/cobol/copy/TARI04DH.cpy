      * ==================================================================
      * COPYBOOK : TARI04DH - BALTIC INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI04DH.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(10).
           05  TARI-QUANTITY              PIC S9(9) COMP.
           05  TARI-BROKER-REF            PIC X(14).
           05  TARI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARI-LINE-COUNT            PIC S9(9) COMP.
           05  TARI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TARI-PORT-OF-DISCHARGE     PIC X(5).
           05  TARI-PRIORITY              PIC S9(9) COMP.
           05  TARI-LIEN-FLAG             PIC X.
           05  TARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARI-CREATED-TS            PIC X(26).
           05  TARI-CREATED-BY            PIC X(12).
           05  TARI-COUNTRY-CODE          PIC X(2).
           05  TARI-FILLER          PIC X(21).
