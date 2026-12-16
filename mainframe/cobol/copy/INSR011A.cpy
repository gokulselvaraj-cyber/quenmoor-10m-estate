      * ==================================================================
      * COPYBOOK : INSR011A - EMEA REINSURANCE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR011A.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSPECTION-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSR-CANCELLED-FLAG        PIC X.
           05  INSR-INSURED-NAME          PIC X(60).
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-REMARKS               PIC X(120).
           05  INSR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-CARGO-CLASS           PIC X(4).
           05  INSR-SURVEYOR-REF          PIC X(12).
           05  INSR-FILLER          PIC X(38).
