      * ==================================================================
      * COPYBOOK : SALR01MX - APAC REINSURANCE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALR01MX.
           05  SALR-REC-TYPE        PIC X(2).
           05  SALR-SALVAGE-NO            PIC X(12).
           05  SALR-REINSURANCE-REF       PIC X(10).
           05  SALR-CANCELLED-FLAG        PIC X.
           05  SALR-STATUS-CODE           PIC X(3).
           05  SALR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALR-REMARKS               PIC X(120).
           05  SALR-APPROVED-FLAG         PIC X.
           05  SALR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALR-PORT-OF-DISCHARGE     PIC X(5).
           05  SALR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALR-CARGO-CLASS           PIC X(4).
           05  SALR-LIEN-FLAG             PIC X.
           05  SALR-FILLER          PIC X(25).
