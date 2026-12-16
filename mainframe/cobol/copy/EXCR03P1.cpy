      * ==================================================================
      * COPYBOOK : EXCR03P1 - GULF REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR03P1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(12).
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-INSURED-NAME          PIC X(60).
           05  EXCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-VOYAGE-REF            PIC X(16).
           05  EXCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-FILLER          PIC X(29).
