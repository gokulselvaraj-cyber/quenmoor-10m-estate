      * ==================================================================
      * COPYBOOK : SETR031F - IBERIA REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR031F.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(12).
           05  SETR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETR-EXPIRY-DATE           PIC 9(8).
           05  SETR-EXPIRY-DATE-R REDEFINES SETR-EXPIRY-DATE.
               10  SETR-YYYY  PIC 9(4).
               10  SETR-MM    PIC 99.
               10  SETR-DD    PIC 99.
           05  SETR-VOYAGE-REF            PIC X(16).
           05  SETR-EFFECTIVE-DATE        PIC 9(8).
           05  SETR-EFFECTIVE-DATE-R REDEFINES SETR-EFFECTIVE-DATE.
               10  SETR-YYYY  PIC 9(4).
               10  SETR-MM    PIC 99.
               10  SETR-DD    PIC 99.
           05  SETR-REMARKS               PIC X(120).
           05  SETR-PORT-OF-DISCHARGE     PIC X(5).
           05  SETR-STATUS-CODE           PIC X(3).
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-LINE-COUNT            PIC S9(9) COMP.
           05  SETR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETR-BROKER-REF            PIC X(14).
           05  SETR-CANCELLED-FLAG        PIC X.
           05  SETR-FILLER          PIC X(19).
