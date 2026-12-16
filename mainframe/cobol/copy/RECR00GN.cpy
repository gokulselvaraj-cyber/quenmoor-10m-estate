      * ==================================================================
      * COPYBOOK : RECR00GN - REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR00GN.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-INSURED-NAME          PIC X(60).
           05  RECR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECR-UPDATED-TS            PIC X(26).
           05  RECR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECR-STATUS-CODE           PIC X(3).
           05  RECR-CURRENCY-CODE         PIC X(3).
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-CANCELLED-FLAG        PIC X.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-LINE-COUNT            PIC S9(9) COMP.
           05  RECR-FILLER          PIC X(39).
