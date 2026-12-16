      * ==================================================================
      * COPYBOOK : INCP01BP - APAC PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP01BP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(16).
           05  INCP-SETTLEMENT-DATE       PIC 9(8).
           05  INCP-SETTLEMENT-DATE-R REDEFINES INCP-SETTLEMENT-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-BROKER-REF            PIC X(14).
           05  INCP-EXPIRY-DATE           PIC 9(8).
           05  INCP-EXPIRY-DATE-R REDEFINES INCP-EXPIRY-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-PRIORITY              PIC S9(9) COMP.
           05  INCP-TREATY-REF            PIC X(12).
           05  INCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCP-VOYAGE-REF            PIC X(16).
           05  INCP-CREATED-TS            PIC X(26).
           05  INCP-FILLER          PIC X(29).
