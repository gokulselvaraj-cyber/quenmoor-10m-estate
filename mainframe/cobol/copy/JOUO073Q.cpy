      * ==================================================================
      * COPYBOOK : JOUO073Q - NORDIC1OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO073Q.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(16).
           05  JOUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUO-PERIL-CODE            PIC X(4).
           05  JOUO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUO-SETTLEMENT-DATE       PIC 9(8).
           05  JOUO-SETTLEMENT-DATE-R REDEFINES JOUO-SETTLEMENT-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUO-UPDATED-TS            PIC X(26).
           05  JOUO-APPROVED-FLAG         PIC X.
           05  JOUO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUO-VOYAGE-REF            PIC X(16).
           05  JOUO-FILLER          PIC X(30).
