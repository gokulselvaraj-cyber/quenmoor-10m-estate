      * ==================================================================
      * COPYBOOK : AUDR00L8 - EMEA REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR00L8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(16).
           05  AUDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDR-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDR-SETTLEMENT-DATE       PIC 9(8).
           05  AUDR-SETTLEMENT-DATE-R REDEFINES AUDR-SETTLEMENT-DATE.
               10  AUDR-YYYY  PIC 9(4).
               10  AUDR-MM    PIC 99.
               10  AUDR-DD    PIC 99.
           05  AUDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDR-BROKER-REF            PIC X(14).
           05  AUDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDR-FILLER          PIC X(36).
