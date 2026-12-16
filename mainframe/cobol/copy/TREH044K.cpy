      * ==================================================================
      * COPYBOOK : TREH044K - BALTIC HULL TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREH044K.
           05  TREH-REC-TYPE        PIC X(2).
           05  TREH-TREATY-NO             PIC X(12).
           05  TREH-HULL-REF              PIC X(10).
           05  TREH-BROKER-REF            PIC X(14).
           05  TREH-PERIL-CODE            PIC X(4).
           05  TREH-CARGO-CLASS           PIC X(4).
           05  TREH-CREATED-BY            PIC X(12).
           05  TREH-PORT-OF-DISCHARGE     PIC X(5).
           05  TREH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREH-CREATED-TS            PIC X(26).
           05  TREH-FILLER          PIC X(36).
