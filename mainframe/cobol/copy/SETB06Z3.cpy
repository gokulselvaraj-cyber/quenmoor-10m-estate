      * ==================================================================
      * COPYBOOK : SETB06Z3 - NORDIC1BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB06Z3.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(10).
           05  SETB-QUANTITY              PIC S9(9) COMP.
           05  SETB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETB-TREATY-REF            PIC X(12).
           05  SETB-VOYAGE-REF            PIC X(16).
           05  SETB-CANCELLED-FLAG        PIC X.
           05  SETB-PORT-OF-DISCHARGE     PIC X(5).
           05  SETB-COUNTRY-CODE          PIC X(2).
           05  SETB-CREATED-BY            PIC X(12).
           05  SETB-SETTLEMENT-DATE       PIC 9(8).
           05  SETB-SETTLEMENT-DATE-R REDEFINES SETB-SETTLEMENT-DATE.
               10  SETB-YYYY  PIC 9(4).
               10  SETB-MM    PIC 99.
               10  SETB-DD    PIC 99.
           05  SETB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETB-FILLER          PIC X(31).
