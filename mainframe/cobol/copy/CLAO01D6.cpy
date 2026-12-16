      * ==================================================================
      * COPYBOOK : CLAO01D6 - APAC OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO01D6.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(16).
           05  CLAO-CREATED-TS            PIC X(26).
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAO-PERIL-CODE            PIC X(4).
           05  CLAO-BROKER-REF            PIC X(14).
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-FILLER          PIC X(34).
