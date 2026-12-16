      * ==================================================================
      * COPYBOOK : BORP07LL - IBERIA1PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP07LL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(10).
           05  BORP-LIEN-FLAG             PIC X.
           05  BORP-APPROVED-FLAG         PIC X.
           05  BORP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-PORT-OF-DISCHARGE     PIC X(5).
           05  BORP-BROKER-REF            PIC X(14).
           05  BORP-PERIL-CODE            PIC X(4).
           05  BORP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORP-CREATED-TS            PIC X(26).
           05  BORP-REMARKS               PIC X(120).
           05  BORP-VESSEL-NAME           PIC X(40).
           05  BORP-COUNTRY-CODE          PIC X(2).
           05  BORP-FILLER          PIC X(25).
