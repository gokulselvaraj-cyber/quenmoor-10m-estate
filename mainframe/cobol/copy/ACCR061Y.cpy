      * ==================================================================
      * COPYBOOK : ACCR061Y - APAC1REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR061Y.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(10).
           05  ACCR-CARGO-CLASS           PIC X(4).
           05  ACCR-BROKER-REF            PIC X(14).
           05  ACCR-PERIL-CODE            PIC X(4).
           05  ACCR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCR-STATUS-CODE           PIC X(3).
           05  ACCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCR-TREATY-REF            PIC X(12).
           05  ACCR-VESSEL-NAME           PIC X(40).
           05  ACCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCR-LINE-COUNT            PIC S9(9) COMP.
           05  ACCR-PORT-OF-LOADING       PIC X(5).
           05  ACCR-FILLER          PIC X(38).
