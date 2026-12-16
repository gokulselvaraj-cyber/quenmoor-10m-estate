      * ==================================================================
      * COPYBOOK : SALB00KL - EMEA BROKER SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALB00KL.
           05  SALB-REC-TYPE        PIC X(2).
           05  SALB-SALVAGE-NO            PIC X(12).
           05  SALB-BROKER-REF            PIC X(12).
           05  SALB-VOYAGE-REF            PIC X(16).
           05  SALB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SALB-CANCELLED-FLAG        PIC X.
           05  SALB-LINE-COUNT            PIC S9(9) COMP.
           05  SALB-CURRENCY-CODE         PIC X(3).
           05  SALB-REMARKS               PIC X(120).
           05  SALB-PORT-OF-LOADING       PIC X(5).
           05  SALB-CARGO-CLASS           PIC X(4).
           05  SALB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALB-FILLER          PIC X(37).
