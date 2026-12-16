      * ==================================================================
      * COPYBOOK : PREB05R5 - APAC1BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB05R5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(16).
           05  PREB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREB-LINE-COUNT            PIC S9(9) COMP.
           05  PREB-VOYAGE-REF            PIC X(16).
           05  PREB-QUANTITY              PIC S9(9) COMP.
           05  PREB-CURRENCY-CODE         PIC X(3).
           05  PREB-PERIL-CODE            PIC X(4).
           05  PREB-UPDATED-TS            PIC X(26).
           05  PREB-FILLER          PIC X(33).
