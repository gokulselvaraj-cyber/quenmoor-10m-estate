      * ==================================================================
      * COPYBOOK : ACCB027M - AMER BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB027M.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(16).
           05  ACCB-CANCELLED-FLAG        PIC X.
           05  ACCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCB-CREATED-TS            PIC X(26).
           05  ACCB-APPROVED-FLAG         PIC X.
           05  ACCB-PERIL-CODE            PIC X(4).
           05  ACCB-EFFECTIVE-DATE        PIC 9(8).
           05  ACCB-EFFECTIVE-DATE-R REDEFINES ACCB-EFFECTIVE-DATE.
               10  ACCB-YYYY  PIC 9(4).
               10  ACCB-MM    PIC 99.
               10  ACCB-DD    PIC 99.
           05  ACCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCB-VOYAGE-REF            PIC X(16).
           05  ACCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCB-FILLER          PIC X(26).
