      * ==================================================================
      * COPYBOOK : PAYI03UG - GULF INLAND PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYI03UG.
           05  PAYI-REC-TYPE        PIC X(2).
           05  PAYI-PAYMENT-NO            PIC X(12).
           05  PAYI-INLAND-REF            PIC X(16).
           05  PAYI-SETTLEMENT-DATE       PIC 9(8).
           05  PAYI-SETTLEMENT-DATE-R REDEFINES PAYI-SETTLEMENT-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-STATUS-CODE           PIC X(3).
           05  PAYI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYI-CANCELLED-FLAG        PIC X.
           05  PAYI-INSURED-NAME          PIC X(60).
           05  PAYI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PAYI-EXPIRY-DATE           PIC 9(8).
           05  PAYI-EXPIRY-DATE-R REDEFINES PAYI-EXPIRY-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-CREATED-TS            PIC X(26).
           05  PAYI-EFFECTIVE-DATE        PIC 9(8).
           05  PAYI-EFFECTIVE-DATE-R REDEFINES PAYI-EFFECTIVE-DATE.
               10  PAYI-YYYY  PIC 9(4).
               10  PAYI-MM    PIC 99.
               10  PAYI-DD    PIC 99.
           05  PAYI-VOYAGE-REF            PIC X(16).
           05  PAYI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYI-APPROVED-FLAG         PIC X.
           05  PAYI-FILLER          PIC X(32).
