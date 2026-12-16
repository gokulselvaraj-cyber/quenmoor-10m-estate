      * ==================================================================
      * COPYBOOK : CESR0537 - EMEA1REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR0537.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(16).
           05  CESR-PRIORITY              PIC S9(9) COMP.
           05  CESR-CANCELLED-FLAG        PIC X.
           05  CESR-PORT-OF-DISCHARGE     PIC X(5).
           05  CESR-QUANTITY              PIC S9(9) COMP.
           05  CESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESR-SURVEYOR-REF          PIC X(12).
           05  CESR-BROKER-REF            PIC X(14).
           05  CESR-PORT-OF-LOADING       PIC X(5).
           05  CESR-FILLER          PIC X(35).
