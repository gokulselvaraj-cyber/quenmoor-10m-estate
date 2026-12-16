      * ==================================================================
      * COPYBOOK : CERB039B - IBERIA BROKER CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERB039B.
           05  CERB-REC-TYPE        PIC X(2).
           05  CERB-CERTIFICATE-NO        PIC X(12).
           05  CERB-BROKER-REF            PIC X(16).
           05  CERB-LIEN-FLAG             PIC X.
           05  CERB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERB-SETTLEMENT-DATE       PIC 9(8).
           05  CERB-SETTLEMENT-DATE-R REDEFINES CERB-SETTLEMENT-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-EFFECTIVE-DATE        PIC 9(8).
           05  CERB-EFFECTIVE-DATE-R REDEFINES CERB-EFFECTIVE-DATE.
               10  CERB-YYYY  PIC 9(4).
               10  CERB-MM    PIC 99.
               10  CERB-DD    PIC 99.
           05  CERB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERB-CREATED-BY            PIC X(12).
           05  CERB-CURRENCY-CODE         PIC X(3).
           05  CERB-FILLER          PIC X(39).
