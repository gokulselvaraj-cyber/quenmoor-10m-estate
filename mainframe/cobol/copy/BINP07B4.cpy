      * ==================================================================
      * COPYBOOK : BINP07B4 - IBERIA1PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP07B4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(10).
           05  BINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINP-VOYAGE-REF            PIC X(16).
           05  BINP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINP-TREATY-REF            PIC X(12).
           05  BINP-SETTLEMENT-DATE       PIC 9(8).
           05  BINP-SETTLEMENT-DATE-R REDEFINES BINP-SETTLEMENT-DATE.
               10  BINP-YYYY  PIC 9(4).
               10  BINP-MM    PIC 99.
               10  BINP-DD    PIC 99.
           05  BINP-SURVEYOR-REF          PIC X(12).
           05  BINP-PERIL-CODE            PIC X(4).
           05  BINP-CREATED-TS            PIC X(26).
           05  BINP-REMARKS               PIC X(120).
           05  BINP-PORT-OF-DISCHARGE     PIC X(5).
           05  BINP-STATUS-CODE           PIC X(3).
           05  BINP-FILLER          PIC X(32).
