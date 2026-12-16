      * ==================================================================
      * COPYBOOK : EXCR0211 - AMER REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR0211.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(12).
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-PORT-OF-LOADING       PIC X(5).
           05  EXCR-VOYAGE-REF            PIC X(16).
           05  EXCR-LIEN-FLAG             PIC X.
           05  EXCR-VESSEL-NAME           PIC X(40).
           05  EXCR-UPDATED-TS            PIC X(26).
           05  EXCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-FILLER          PIC X(29).
