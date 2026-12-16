      * ==================================================================
      * COPYBOOK : CONR03TM - GULF REINSURANCE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR03TM.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONTAINER-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(12).
           05  CONR-SETTLEMENT-DATE       PIC 9(8).
           05  CONR-SETTLEMENT-DATE-R REDEFINES CONR-SETTLEMENT-DATE.
               10  CONR-YYYY  PIC 9(4).
               10  CONR-MM    PIC 99.
               10  CONR-DD    PIC 99.
           05  CONR-PRIORITY              PIC S9(9) COMP.
           05  CONR-PORT-OF-DISCHARGE     PIC X(5).
           05  CONR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONR-INSURED-NAME          PIC X(60).
           05  CONR-SURVEYOR-REF          PIC X(12).
           05  CONR-CURRENCY-CODE         PIC X(3).
           05  CONR-LIEN-FLAG             PIC X.
           05  CONR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONR-UPDATED-TS            PIC X(26).
           05  CONR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONR-FILLER          PIC X(26).
