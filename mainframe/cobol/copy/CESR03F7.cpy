      * ==================================================================
      * COPYBOOK : CESR03F7 - GULF REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR03F7.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(12).
           05  CESR-STATUS-CODE           PIC X(3).
           05  CESR-TREATY-REF            PIC X(12).
           05  CESR-VESSEL-NAME           PIC X(40).
           05  CESR-COUNTRY-CODE          PIC X(2).
           05  CESR-CONTACT-EMAIL         PIC X(80).
           05  CESR-CARGO-CLASS           PIC X(4).
           05  CESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESR-FILLER          PIC X(35).
