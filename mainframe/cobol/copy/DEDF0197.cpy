      * ==================================================================
      * COPYBOOK : DEDF0197 - APAC FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF0197.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(16).
           05  DEDF-BROKER-REF            PIC X(14).
           05  DEDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDF-CANCELLED-FLAG        PIC X.
           05  DEDF-CREATED-TS            PIC X(26).
           05  DEDF-PORT-OF-LOADING       PIC X(5).
           05  DEDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDF-EFFECTIVE-DATE        PIC 9(8).
           05  DEDF-EFFECTIVE-DATE-R REDEFINES DEDF-EFFECTIVE-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDF-QUANTITY              PIC S9(9) COMP.
           05  DEDF-STATUS-CODE           PIC X(3).
           05  DEDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDF-SETTLEMENT-DATE       PIC 9(8).
           05  DEDF-SETTLEMENT-DATE-R REDEFINES DEDF-SETTLEMENT-DATE.
               10  DEDF-YYYY  PIC 9(4).
               10  DEDF-MM    PIC 99.
               10  DEDF-DD    PIC 99.
           05  DEDF-FILLER          PIC X(35).
