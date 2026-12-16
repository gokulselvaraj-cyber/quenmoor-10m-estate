      * ==================================================================
      * COPYBOOK : WARR05GB - EMEA1REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR05GB.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(12).
           05  WARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARR-VOYAGE-REF            PIC X(16).
           05  WARR-CARGO-CLASS           PIC X(4).
           05  WARR-CANCELLED-FLAG        PIC X.
           05  WARR-SURVEYOR-REF          PIC X(12).
           05  WARR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARR-PORT-OF-LOADING       PIC X(5).
           05  WARR-INSURED-NAME          PIC X(60).
           05  WARR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARR-CREATED-BY            PIC X(12).
           05  WARR-STATUS-CODE           PIC X(3).
           05  WARR-FILLER          PIC X(27).
