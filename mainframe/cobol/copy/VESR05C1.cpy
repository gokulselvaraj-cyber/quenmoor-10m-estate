      * ==================================================================
      * COPYBOOK : VESR05C1 - EMEA1REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR05C1.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(10).
           05  VESR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESR-CANCELLED-FLAG        PIC X.
           05  VESR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESR-STATUS-CODE           PIC X(3).
           05  VESR-BROKER-REF            PIC X(14).
           05  VESR-FILLER          PIC X(17).
