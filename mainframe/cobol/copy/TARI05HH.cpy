      * ==================================================================
      * COPYBOOK : TARI05HH - EMEA1INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI05HH.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(10).
           05  TARI-BROKER-REF            PIC X(14).
           05  TARI-INSURED-NAME          PIC X(60).
           05  TARI-TREATY-REF            PIC X(12).
           05  TARI-CURRENCY-CODE         PIC X(3).
           05  TARI-LIEN-FLAG             PIC X.
           05  TARI-PRIORITY              PIC S9(9) COMP.
           05  TARI-CREATED-TS            PIC X(26).
           05  TARI-QUANTITY              PIC S9(9) COMP.
           05  TARI-FILLER          PIC X(21).
