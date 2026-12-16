      * ==================================================================
      * COPYBOOK : TREB04HW - LEVANT BROKER TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREB04HW.
           05  TREB-REC-TYPE        PIC X(2).
           05  TREB-TREATY-NO             PIC X(12).
           05  TREB-BROKER-REF            PIC X(12).
           05  TREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREB-STATUS-CODE           PIC X(3).
           05  TREB-APPROVED-FLAG         PIC X.
           05  TREB-CARGO-CLASS           PIC X(4).
           05  TREB-SURVEYOR-REF          PIC X(12).
           05  TREB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREB-PERIL-CODE            PIC X(4).
           05  TREB-FILLER          PIC X(36).
