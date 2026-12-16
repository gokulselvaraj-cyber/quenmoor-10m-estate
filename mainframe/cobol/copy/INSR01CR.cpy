      * ==================================================================
      * COPYBOOK : INSR01CR - APAC REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR01CR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-UPDATED-TS            PIC X(26).
           05  INSR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-REMARKS               PIC X(120).
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-CANCELLED-FLAG        PIC X.
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-CURRENCY-CODE         PIC X(3).
           05  INSR-FILLER          PIC X(19).
