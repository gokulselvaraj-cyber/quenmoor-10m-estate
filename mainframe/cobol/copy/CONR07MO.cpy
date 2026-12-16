      * ==================================================================
      * COPYBOOK : CONR07MO - IBERIA1REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR07MO.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(12).
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONR-TREATY-REF            PIC X(12).
           05  CONR-PRIORITY              PIC S9(9) COMP.
           05  CONR-CURRENCY-CODE         PIC X(3).
           05  CONR-SURVEYOR-REF          PIC X(12).
           05  CONR-APPROVED-FLAG         PIC X.
           05  CONR-CARGO-CLASS           PIC X(4).
           05  CONR-STATUS-CODE           PIC X(3).
           05  CONR-FILLER          PIC X(16).
