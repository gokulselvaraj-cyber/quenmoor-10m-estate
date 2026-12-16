      * ==================================================================
      * COPYBOOK : ADJR00V2 - EMEA REINSURANCE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJR00V2.
           05  ADJR-REC-TYPE        PIC X(2).
           05  ADJR-ADJUSTER-NO           PIC X(12).
           05  ADJR-REINSURANCE-REF       PIC X(12).
           05  ADJR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJR-QUANTITY              PIC S9(9) COMP.
           05  ADJR-PRIORITY              PIC S9(9) COMP.
           05  ADJR-VOYAGE-REF            PIC X(16).
           05  ADJR-SURVEYOR-REF          PIC X(12).
           05  ADJR-BROKER-REF            PIC X(14).
           05  ADJR-CANCELLED-FLAG        PIC X.
           05  ADJR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ADJR-FILLER          PIC X(30).
