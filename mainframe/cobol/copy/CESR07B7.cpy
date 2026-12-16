      * ==================================================================
      * COPYBOOK : CESR07B7 - IBERIA1REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR07B7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(10).
           05  CESR-UPDATED-TS            PIC X(26).
           05  CESR-APPROVED-FLAG         PIC X.
           05  CESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESR-STATUS-CODE           PIC X(3).
           05  CESR-CANCELLED-FLAG        PIC X.
           05  CESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESR-CONTACT-EMAIL         PIC X(80).
           05  CESR-SURVEYOR-REF          PIC X(12).
           05  CESR-PORT-OF-DISCHARGE     PIC X(5).
           05  CESR-FILLER          PIC X(35).
