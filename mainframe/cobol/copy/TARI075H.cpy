      * ==================================================================
      * COPYBOOK : TARI075H - NORDIC1INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI075H.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(12).
           05  TARI-QUANTITY              PIC S9(9) COMP.
           05  TARI-CURRENCY-CODE         PIC X(3).
           05  TARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARI-SURVEYOR-REF          PIC X(12).
           05  TARI-CANCELLED-FLAG        PIC X.
           05  TARI-PERIL-CODE            PIC X(4).
           05  TARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARI-APPROVED-FLAG         PIC X.
           05  TARI-TREATY-REF            PIC X(12).
           05  TARI-BROKER-REF            PIC X(14).
           05  TARI-LIEN-FLAG             PIC X.
           05  TARI-COUNTRY-CODE          PIC X(2).
           05  TARI-FILLER          PIC X(21).
