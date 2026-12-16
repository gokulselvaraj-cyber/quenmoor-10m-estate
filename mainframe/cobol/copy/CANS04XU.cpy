      * ==================================================================
      * COPYBOOK : CANS04XU - LEVANT STORAGE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANS04XU.
           05  CANS-REC-TYPE        PIC X(2).
           05  CANS-CANCELLATION-NO       PIC X(12).
           05  CANS-STORAGE-REF           PIC X(10).
           05  CANS-SETTLEMENT-DATE       PIC 9(8).
           05  CANS-SETTLEMENT-DATE-R REDEFINES CANS-SETTLEMENT-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-VOYAGE-REF            PIC X(16).
           05  CANS-BROKER-REF            PIC X(14).
           05  CANS-CREATED-BY            PIC X(12).
           05  CANS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANS-STATUS-CODE           PIC X(3).
           05  CANS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANS-EFFECTIVE-DATE        PIC 9(8).
           05  CANS-EFFECTIVE-DATE-R REDEFINES CANS-EFFECTIVE-DATE.
               10  CANS-YYYY  PIC 9(4).
               10  CANS-MM    PIC 99.
               10  CANS-DD    PIC 99.
           05  CANS-QUANTITY              PIC S9(9) COMP.
           05  CANS-PRIORITY              PIC S9(9) COMP.
           05  CANS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CANS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANS-FILLER          PIC X(34).
