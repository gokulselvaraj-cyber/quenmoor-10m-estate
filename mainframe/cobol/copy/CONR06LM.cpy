      * ==================================================================
      * COPYBOOK : CONR06LM - AMER1REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR06LM.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONR-SETTLEMENT-DATE       PIC 9(8).
           05  CONR-SETTLEMENT-DATE-R REDEFINES CONR-SETTLEMENT-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONR-STATUS-CODE           PIC X(3).
           05  CONR-EFFECTIVE-DATE        PIC 9(8).
           05  CONR-EFFECTIVE-DATE-R REDEFINES CONR-EFFECTIVE-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-SURVEYOR-REF          PIC X(12).
           05  CONR-CARGO-CLASS           PIC X(4).
           05  CONR-QUANTITY              PIC S9(9) COMP.
           05  CONR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-VOYAGE-REF            PIC X(16).
           05  CONR-REMARKS               PIC X(120).
           05  CONR-FILLER          PIC X(26).
