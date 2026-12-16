      * ==================================================================
      * COPYBOOK : DEPR0139 - EMEA REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR0139.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(10).
           05  DEPR-LIEN-FLAG             PIC X.
           05  DEPR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPR-QUANTITY              PIC S9(9) COMP.
           05  DEPR-STATUS-CODE           PIC X(3).
           05  DEPR-CARGO-CLASS           PIC X(4).
           05  DEPR-BROKER-REF            PIC X(14).
           05  DEPR-CREATED-BY            PIC X(12).
           05  DEPR-INSURED-NAME          PIC X(60).
           05  DEPR-VESSEL-NAME           PIC X(40).
           05  DEPR-FILLER          PIC X(37).
