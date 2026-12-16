      * ==================================================================
      * COPYBOOK : SURR03J4 - GULF REINSURANCE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURR03J4.
           05  SURR-REC-TYPE        PIC X(2).
           05  SURR-SURVEYOR-NO           PIC X(12).
           05  SURR-REINSURANCE-REF       PIC X(16).
           05  SURR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURR-PERIL-CODE            PIC X(4).
           05  SURR-REMARKS               PIC X(120).
           05  SURR-INSURED-NAME          PIC X(60).
           05  SURR-VOYAGE-REF            PIC X(16).
           05  SURR-STATUS-CODE           PIC X(3).
           05  SURR-CANCELLED-FLAG        PIC X.
           05  SURR-CARGO-CLASS           PIC X(4).
           05  SURR-SURVEYOR-REF          PIC X(12).
           05  SURR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURR-APPROVED-FLAG         PIC X.
           05  SURR-FILLER          PIC X(32).
