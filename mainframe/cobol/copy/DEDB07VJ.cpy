      * ==================================================================
      * COPYBOOK : DEDB07VJ - GULF1BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB07VJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(16).
           05  DEDB-PRIORITY              PIC S9(9) COMP.
           05  DEDB-SURVEYOR-REF          PIC X(12).
           05  DEDB-APPROVED-FLAG         PIC X.
           05  DEDB-PERIL-CODE            PIC X(4).
           05  DEDB-PORT-OF-LOADING       PIC X(5).
           05  DEDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDB-VOYAGE-REF            PIC X(16).
           05  DEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDB-LINE-COUNT            PIC S9(9) COMP.
           05  DEDB-FILLER          PIC X(23).
