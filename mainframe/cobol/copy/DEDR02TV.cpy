      * ==================================================================
      * COPYBOOK : DEDR02TV - IBERIA REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR02TV.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(16).
           05  DEDR-COUNTRY-CODE          PIC X(2).
           05  DEDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDR-PORT-OF-LOADING       PIC X(5).
           05  DEDR-EXPIRY-DATE           PIC 9(8).
           05  DEDR-EXPIRY-DATE-R REDEFINES DEDR-EXPIRY-DATE.
               10  DEDR-YYYY  PIC 9(4).
               10  DEDR-MM    PIC 99.
               10  DEDR-DD    PIC 99.
           05  DEDR-LINE-COUNT            PIC S9(9) COMP.
           05  DEDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDR-PRIORITY              PIC S9(9) COMP.
           05  DEDR-FILLER          PIC X(35).
