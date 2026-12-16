      * ==================================================================
      * COPYBOOK : CONB00JA - BROKER CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB00JA.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONTAINER-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-CONTACT-EMAIL         PIC X(80).
           05  CONB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONB-EXPIRY-DATE           PIC 9(8).
           05  CONB-EXPIRY-DATE-R REDEFINES CONB-EXPIRY-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-INSURED-NAME          PIC X(60).
           05  CONB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONB-CARGO-CLASS           PIC X(4).
           05  CONB-CREATED-TS            PIC X(26).
           05  CONB-PORT-OF-DISCHARGE     PIC X(5).
           05  CONB-PRIORITY              PIC S9(9) COMP.
           05  CONB-FILLER          PIC X(38).
