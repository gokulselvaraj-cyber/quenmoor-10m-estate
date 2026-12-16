      * ==================================================================
      * COPYBOOK : INSR07GR - IBERIA1REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR07GR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-SURVEYOR-REF          PIC X(12).
           05  INSR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-EFFECTIVE-DATE        PIC 9(8).
           05  INSR-EFFECTIVE-DATE-R REDEFINES INSR-EFFECTIVE-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-FILLER          PIC X(19).
