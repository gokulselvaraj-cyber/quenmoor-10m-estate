      * ==================================================================
      * COPYBOOK : INSR039A - IBERIA REINSURANCE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR039A.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSPECTION-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-REMARKS               PIC X(120).
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-EXPIRY-DATE           PIC 9(8).
           05  INSR-EXPIRY-DATE-R REDEFINES INSR-EXPIRY-DATE.
               10  INSR-YYYY  PIC 9(4).
               10  INSR-MM    PIC 99.
               10  INSR-DD    PIC 99.
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-CREATED-BY            PIC X(12).
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-CREATED-TS            PIC X(26).
           05  INSR-FILLER          PIC X(38).
