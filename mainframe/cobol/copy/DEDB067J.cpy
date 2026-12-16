      * ==================================================================
      * COPYBOOK : DEDB067J - AMER1BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB067J.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(16).
           05  DEDB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDB-APPROVED-FLAG         PIC X.
           05  DEDB-PERIL-CODE            PIC X(4).
           05  DEDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDB-LIEN-FLAG             PIC X.
           05  DEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDB-PRIORITY              PIC S9(9) COMP.
           05  DEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDB-FILLER          PIC X(23).
