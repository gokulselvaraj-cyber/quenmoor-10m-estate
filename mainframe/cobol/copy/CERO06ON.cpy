      * ==================================================================
      * COPYBOOK : CERO06ON - NORDIC1OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO06ON.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(12).
           05  CERO-SETTLEMENT-DATE       PIC 9(8).
           05  CERO-SETTLEMENT-DATE-R REDEFINES CERO-SETTLEMENT-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERO-EFFECTIVE-DATE        PIC 9(8).
           05  CERO-EFFECTIVE-DATE-R REDEFINES CERO-EFFECTIVE-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-EXPIRY-DATE           PIC 9(8).
           05  CERO-EXPIRY-DATE-R REDEFINES CERO-EXPIRY-DATE.
               10  CERO-YYYY  PIC 9(4).
               10  CERO-MM    PIC 99.
               10  CERO-DD    PIC 99.
           05  CERO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERO-UPDATED-TS            PIC X(26).
           05  CERO-PORT-OF-DISCHARGE     PIC X(5).
           05  CERO-VOYAGE-REF            PIC X(16).
           05  CERO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERO-FILLER          PIC X(39).
