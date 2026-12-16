      * ==================================================================
      * COPYBOOK : INSR01WR - AMER REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR01WR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-SURVEYOR-REF          PIC X(12).
           05  INSR-CARGO-CLASS           PIC X(4).
           05  INSR-LIEN-FLAG             PIC X.
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-SETTLEMENT-DATE       PIC 9(8).
           05  INSR-SETTLEMENT-DATE-R REDEFINES INSR-SETTLEMENT-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-FILLER          PIC X(19).
