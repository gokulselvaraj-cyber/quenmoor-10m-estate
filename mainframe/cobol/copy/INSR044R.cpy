      * ==================================================================
      * COPYBOOK : INSR044R - BALTIC REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR044R.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSR-VOYAGE-REF            PIC X(16).
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-EXPIRY-DATE           PIC 9(8).
           05  INSR-EXPIRY-DATE-R REDEFINES INSR-EXPIRY-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-FILLER          PIC X(19).
