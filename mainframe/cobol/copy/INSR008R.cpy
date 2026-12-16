      * ==================================================================
      * COPYBOOK : INSR008R - REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR008R.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-SURVEYOR-REF          PIC X(12).
           05  INSR-SETTLEMENT-DATE       PIC 9(8).
           05  INSR-SETTLEMENT-DATE-R REDEFINES INSR-SETTLEMENT-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-CONTACT-EMAIL         PIC X(80).
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-REMARKS               PIC X(120).
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-FILLER          PIC X(19).
