      * ==================================================================
      * COPYBOOK : DEDR029V - NORDIC REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR029V.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(16).
           05  DEDR-VOYAGE-REF            PIC X(16).
           05  DEDR-TREATY-REF            PIC X(12).
           05  DEDR-STATUS-CODE           PIC X(3).
           05  DEDR-EXPIRY-DATE           PIC 9(8).
           05  DEDR-EXPIRY-DATE-R REDEFINES DEDR-EXPIRY-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-LINE-COUNT            PIC S9(9) COMP.
           05  DEDR-CARGO-CLASS           PIC X(4).
           05  DEDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDR-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDR-EFFECTIVE-DATE        PIC 9(8).
           05  DEDR-EFFECTIVE-DATE-R REDEFINES DEDR-EFFECTIVE-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-VESSEL-NAME           PIC X(40).
           05  DEDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDR-FILLER          PIC X(35).
