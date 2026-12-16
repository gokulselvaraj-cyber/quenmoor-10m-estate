      * ==================================================================
      * COPYBOOK : DEDF03H7 - GULF FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF03H7.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(12).
           05  DEDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDF-PRIORITY              PIC S9(9) COMP.
           05  DEDF-PERIL-CODE            PIC X(4).
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-CREATED-TS            PIC X(26).
           05  DEDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDF-CURRENCY-CODE         PIC X(3).
           05  DEDF-INSURED-NAME          PIC X(60).
           05  DEDF-BROKER-REF            PIC X(14).
           05  DEDF-QUANTITY              PIC S9(9) COMP.
           05  DEDF-CONTACT-EMAIL         PIC X(80).
           05  DEDF-FILLER          PIC X(35).
