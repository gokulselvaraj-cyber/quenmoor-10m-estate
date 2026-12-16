      * ==================================================================
      * COPYBOOK : CESR0177 - APAC REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR0177.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(12).
           05  CESR-STATUS-CODE           PIC X(3).
           05  CESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESR-APPROVED-FLAG         PIC X.
           05  CESR-PRIORITY              PIC S9(9) COMP.
           05  CESR-QUANTITY              PIC S9(9) COMP.
           05  CESR-VOYAGE-REF            PIC X(16).
           05  CESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESR-FILLER          PIC X(35).
