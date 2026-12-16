      * ==================================================================
      * COPYBOOK : EXCR00X1 - EMEA REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR00X1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(16).
           05  EXCR-VOYAGE-REF            PIC X(16).
           05  EXCR-CREATED-TS            PIC X(26).
           05  EXCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCR-VESSEL-NAME           PIC X(40).
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCR-PORT-OF-LOADING       PIC X(5).
           05  EXCR-CONTACT-EMAIL         PIC X(80).
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-CARGO-CLASS           PIC X(4).
           05  EXCR-QUANTITY              PIC S9(9) COMP.
           05  EXCR-FILLER          PIC X(29).
