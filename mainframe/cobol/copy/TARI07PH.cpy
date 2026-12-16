      * ==================================================================
      * COPYBOOK : TARI07PH - IBERIA1INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI07PH.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(16).
           05  TARI-PORT-OF-DISCHARGE     PIC X(5).
           05  TARI-CARGO-CLASS           PIC X(4).
           05  TARI-SURVEYOR-REF          PIC X(12).
           05  TARI-SETTLEMENT-DATE       PIC 9(8).
           05  TARI-SETTLEMENT-DATE-R REDEFINES TARI-SETTLEMENT-DATE.
               10  TARI-YYYY  PIC 9(4).
               10  TARI-MM    PIC 99.
               10  TARI-DD    PIC 99.
           05  TARI-BROKER-REF            PIC X(14).
           05  TARI-PERIL-CODE            PIC X(4).
           05  TARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARI-CANCELLED-FLAG        PIC X.
           05  TARI-PRIORITY              PIC S9(9) COMP.
           05  TARI-FILLER          PIC X(21).
