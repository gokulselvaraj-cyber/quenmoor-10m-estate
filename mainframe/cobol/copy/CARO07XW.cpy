      * ==================================================================
      * COPYBOOK : CARO07XW - GULF1OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO07XW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(16).
           05  CARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARO-REMARKS               PIC X(120).
           05  CARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARO-APPROVED-FLAG         PIC X.
           05  CARO-VESSEL-NAME           PIC X(40).
           05  CARO-CANCELLED-FLAG        PIC X.
           05  CARO-COUNTRY-CODE          PIC X(2).
           05  CARO-PORT-OF-DISCHARGE     PIC X(5).
           05  CARO-SURVEYOR-REF          PIC X(12).
           05  CARO-LINE-COUNT            PIC S9(9) COMP.
           05  CARO-FILLER          PIC X(36).
