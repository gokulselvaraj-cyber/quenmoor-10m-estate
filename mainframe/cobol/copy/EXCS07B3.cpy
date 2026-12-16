      * ==================================================================
      * COPYBOOK : EXCS07B3 - IBERIA1STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS07B3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(16).
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-COUNTRY-CODE          PIC X(2).
           05  EXCS-UPDATED-TS            PIC X(26).
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-CARGO-CLASS           PIC X(4).
           05  EXCS-APPROVED-FLAG         PIC X.
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-REMARKS               PIC X(120).
           05  EXCS-FILLER          PIC X(31).
