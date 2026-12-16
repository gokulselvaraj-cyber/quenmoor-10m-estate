      * ==================================================================
      * COPYBOOK : PERR00MJ - EMEA REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR00MJ.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(10).
           05  PERR-SURVEYOR-REF          PIC X(12).
           05  PERR-LIEN-FLAG             PIC X.
           05  PERR-PRIORITY              PIC S9(9) COMP.
           05  PERR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERR-INSURED-NAME          PIC X(60).
           05  PERR-CREATED-BY            PIC X(12).
           05  PERR-CARGO-CLASS           PIC X(4).
           05  PERR-PERIL-CODE            PIC X(4).
           05  PERR-VESSEL-NAME           PIC X(40).
           05  PERR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERR-FILLER          PIC X(35).
