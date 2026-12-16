      * ==================================================================
      * COPYBOOK : DOCT04SC - LEVANT TRANSIT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCT04SC.
           05  DOCT-REC-TYPE        PIC X(2).
           05  DOCT-DOCUMENT-NO           PIC X(12).
           05  DOCT-TRANSIT-REF           PIC X(12).
           05  DOCT-CARGO-CLASS           PIC X(4).
           05  DOCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCT-CREATED-TS            PIC X(26).
           05  DOCT-CANCELLED-FLAG        PIC X.
           05  DOCT-CONTACT-EMAIL         PIC X(80).
           05  DOCT-REMARKS               PIC X(120).
           05  DOCT-VESSEL-NAME           PIC X(40).
           05  DOCT-FILLER          PIC X(28).
