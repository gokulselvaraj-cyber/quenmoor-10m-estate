      * ==================================================================
      * COPYBOOK : SALR026X - AMER REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR026X.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(12).
           05  SALR-BROKER-REF            PIC X(14).
           05  SALR-CANCELLED-FLAG        PIC X.
           05  SALR-APPROVED-FLAG         PIC X.
           05  SALR-VOYAGE-REF            PIC X(16).
           05  SALR-CARGO-CLASS           PIC X(4).
           05  SALR-CURRENCY-CODE         PIC X(3).
           05  SALR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALR-FILLER          PIC X(25).
