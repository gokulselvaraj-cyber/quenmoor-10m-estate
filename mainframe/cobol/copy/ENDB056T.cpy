      * ==================================================================
      * COPYBOOK : ENDB056T - EMEA1BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB056T.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(12).
           05  ENDB-APPROVED-FLAG         PIC X.
           05  ENDB-VOYAGE-REF            PIC X(16).
           05  ENDB-CONTACT-EMAIL         PIC X(80).
           05  ENDB-SURVEYOR-REF          PIC X(12).
           05  ENDB-EXPIRY-DATE           PIC 9(8).
           05  ENDB-EXPIRY-DATE-R REDEFINES ENDB-EXPIRY-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-PORT-OF-LOADING       PIC X(5).
           05  ENDB-CANCELLED-FLAG        PIC X.
           05  ENDB-SETTLEMENT-DATE       PIC 9(8).
           05  ENDB-SETTLEMENT-DATE-R REDEFINES ENDB-SETTLEMENT-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-PERIL-CODE            PIC X(4).
           05  ENDB-CURRENCY-CODE         PIC X(3).
           05  ENDB-PRIORITY              PIC S9(9) COMP.
           05  ENDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDB-FILLER          PIC X(21).
