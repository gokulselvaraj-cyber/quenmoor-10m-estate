      * ==================================================================
      * COPYBOOK : PORB05W2 - APAC1BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB05W2.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(16).
           05  PORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-TREATY-REF            PIC X(12).
           05  PORB-CREATED-BY            PIC X(12).
           05  PORB-CREATED-TS            PIC X(26).
           05  PORB-APPROVED-FLAG         PIC X.
           05  PORB-QUANTITY              PIC S9(9) COMP.
           05  PORB-EXPIRY-DATE           PIC 9(8).
           05  PORB-EXPIRY-DATE-R REDEFINES PORB-EXPIRY-DATE.
               10  PORB-YYYY  PIC 9(4).
               10  PORB-MM    PIC 99.
               10  PORB-DD    PIC 99.
           05  PORB-REMARKS               PIC X(120).
           05  PORB-PERIL-CODE            PIC X(4).
           05  PORB-FILLER          PIC X(18).
