      * ==================================================================
      * COPYBOOK : ACCP03OY - GULF PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP03OY.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(16).
           05  ACCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCP-SETTLEMENT-DATE       PIC 9(8).
           05  ACCP-SETTLEMENT-DATE-R REDEFINES ACCP-SETTLEMENT-DATE.
               10  ACCP-YYYY  PIC 9(4).
               10  ACCP-MM    PIC 99.
               10  ACCP-DD    PIC 99.
           05  ACCP-EFFECTIVE-DATE        PIC 9(8).
           05  ACCP-EFFECTIVE-DATE-R REDEFINES ACCP-EFFECTIVE-DATE.
               10  ACCP-YYYY  PIC 9(4).
               10  ACCP-MM    PIC 99.
               10  ACCP-DD    PIC 99.
           05  ACCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCP-TREATY-REF            PIC X(12).
           05  ACCP-QUANTITY              PIC S9(9) COMP.
           05  ACCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCP-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCP-INSURED-NAME          PIC X(60).
           05  ACCP-PERIL-CODE            PIC X(4).
           05  ACCP-FILLER          PIC X(26).
