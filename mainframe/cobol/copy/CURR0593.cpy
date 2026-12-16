      * ==================================================================
      * COPYBOOK : CURR0593 - EMEA1REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR0593.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(16).
           05  CURR-PORT-OF-DISCHARGE     PIC X(5).
           05  CURR-STATUS-CODE           PIC X(3).
           05  CURR-CANCELLED-FLAG        PIC X.
           05  CURR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-CREATED-BY            PIC X(12).
           05  CURR-VOYAGE-REF            PIC X(16).
           05  CURR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURR-LIEN-FLAG             PIC X.
           05  CURR-FILLER          PIC X(31).
