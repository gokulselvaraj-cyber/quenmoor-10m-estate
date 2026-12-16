      * ==================================================================
      * COPYBOOK : DOCL032O - IBERIA LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL032O.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(12).
           05  DOCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCL-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCL-PERIL-CODE            PIC X(4).
           05  DOCL-CANCELLED-FLAG        PIC X.
           05  DOCL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCL-FILLER          PIC X(16).
