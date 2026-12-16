      * ==================================================================
      * COPYBOOK : SURR0434 - BALTIC REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR0434.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(10).
           05  SURR-EFFECTIVE-DATE        PIC 9(8).
           05  SURR-EFFECTIVE-DATE-R REDEFINES SURR-EFFECTIVE-DATE.
               10  SURR-YYYY  PIC 9(4).
               10  SURR-MM    PIC 99.
               10  SURR-DD    PIC 99.
           05  SURR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURR-APPROVED-FLAG         PIC X.
           05  SURR-BROKER-REF            PIC X(14).
           05  SURR-PRIORITY              PIC S9(9) COMP.
           05  SURR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURR-LINE-COUNT            PIC S9(9) COMP.
           05  SURR-FILLER          PIC X(32).
