      * ==================================================================
      * COPYBOOK : TARI06LH - AMER1INLAND TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARI06LH.
           05  TARI-REC-TYPE        PIC X(2).
           05  TARI-TARIFF-NO             PIC X(12).
           05  TARI-INLAND-REF            PIC X(12).
           05  TARI-EFFECTIVE-DATE        PIC 9(8).
           05  TARI-EFFECTIVE-DATE-R REDEFINES TARI-EFFECTIVE-DATE.
               10  TARI-YYYY  PIC 9(4).
               10  TARI-MM    PIC 99.
               10  TARI-DD    PIC 99.
           05  TARI-VESSEL-NAME           PIC X(40).
           05  TARI-CANCELLED-FLAG        PIC X.
           05  TARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARI-CREATED-TS            PIC X(26).
           05  TARI-LINE-COUNT            PIC S9(9) COMP.
           05  TARI-INSURED-NAME          PIC X(60).
           05  TARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARI-STATUS-CODE           PIC X(3).
           05  TARI-PERIL-CODE            PIC X(4).
           05  TARI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARI-FILLER          PIC X(21).
