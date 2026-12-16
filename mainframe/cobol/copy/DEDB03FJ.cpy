      * ==================================================================
      * COPYBOOK : DEDB03FJ - GULF BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB03FJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(16).
           05  DEDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDB-LINE-COUNT            PIC S9(9) COMP.
           05  DEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDB-COUNTRY-CODE          PIC X(2).
           05  DEDB-CANCELLED-FLAG        PIC X.
           05  DEDB-FILLER          PIC X(23).
