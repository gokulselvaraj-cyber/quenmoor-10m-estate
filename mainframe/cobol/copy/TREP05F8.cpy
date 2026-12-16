      * ==================================================================
      * COPYBOOK : TREP05F8 - EMEA1PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP05F8.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(16).
           05  TREP-LIEN-FLAG             PIC X.
           05  TREP-CARGO-CLASS           PIC X(4).
           05  TREP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREP-PERIL-CODE            PIC X(4).
           05  TREP-REMARKS               PIC X(120).
           05  TREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREP-BROKER-REF            PIC X(14).
           05  TREP-FILLER          PIC X(36).
