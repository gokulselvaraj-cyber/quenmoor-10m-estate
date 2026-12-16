      * ==================================================================
      * COPYBOOK : LIMR033E - IBERIA REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR033E.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(10).
           05  LIMR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMR-PORT-OF-LOADING       PIC X(5).
           05  LIMR-BROKER-REF            PIC X(14).
           05  LIMR-PERIL-CODE            PIC X(4).
           05  LIMR-SURVEYOR-REF          PIC X(12).
           05  LIMR-VESSEL-NAME           PIC X(40).
           05  LIMR-CANCELLED-FLAG        PIC X.
           05  LIMR-FILLER          PIC X(18).
