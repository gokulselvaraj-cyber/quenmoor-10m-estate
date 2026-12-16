      * ==================================================================
      * COPYBOOK : ALLH06UM - NORDIC1HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH06UM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(12).
           05  ALLH-BROKER-REF            PIC X(14).
           05  ALLH-LIEN-FLAG             PIC X.
           05  ALLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLH-CONTACT-EMAIL         PIC X(80).
           05  ALLH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLH-PERIL-CODE            PIC X(4).
           05  ALLH-STATUS-CODE           PIC X(3).
           05  ALLH-CARGO-CLASS           PIC X(4).
           05  ALLH-CURRENCY-CODE         PIC X(3).
           05  ALLH-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLH-FILLER          PIC X(38).
