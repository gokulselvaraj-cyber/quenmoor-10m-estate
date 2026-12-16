      * ==================================================================
      * COPYBOOK : RATB01D4 - APAC BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB01D4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(12).
           05  RATB-VOYAGE-REF            PIC X(16).
           05  RATB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATB-LIEN-FLAG             PIC X.
           05  RATB-PORT-OF-LOADING       PIC X(5).
           05  RATB-LINE-COUNT            PIC S9(9) COMP.
           05  RATB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATB-CURRENCY-CODE         PIC X(3).
           05  RATB-FILLER          PIC X(32).
