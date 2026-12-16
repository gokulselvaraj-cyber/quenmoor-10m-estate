      * ==================================================================
      * COPYBOOK : CESI086V - GULF1INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI086V.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(16).
           05  CESI-QUANTITY              PIC S9(9) COMP.
           05  CESI-PERIL-CODE            PIC X(4).
           05  CESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESI-CANCELLED-FLAG        PIC X.
           05  CESI-PORT-OF-DISCHARGE     PIC X(5).
           05  CESI-STATUS-CODE           PIC X(3).
           05  CESI-PORT-OF-LOADING       PIC X(5).
           05  CESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESI-BROKER-REF            PIC X(14).
           05  CESI-FILLER          PIC X(23).
