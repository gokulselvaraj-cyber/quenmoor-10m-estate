      * ==================================================================
      * COPYBOOK : DEPR03B9 - IBERIA REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR03B9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(10).
           05  DEPR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPR-COUNTRY-CODE          PIC X(2).
           05  DEPR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPR-STATUS-CODE           PIC X(3).
           05  DEPR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPR-PORT-OF-LOADING       PIC X(5).
           05  DEPR-CREATED-TS            PIC X(26).
           05  DEPR-BROKER-REF            PIC X(14).
           05  DEPR-INSURED-NAME          PIC X(60).
           05  DEPR-FILLER          PIC X(37).
