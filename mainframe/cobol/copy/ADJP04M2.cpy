      * ==================================================================
      * COPYBOOK : ADJP04M2 - LEVANT PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP04M2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(16).
           05  ADJP-QUANTITY              PIC S9(9) COMP.
           05  ADJP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJP-VOYAGE-REF            PIC X(16).
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-INSURED-NAME          PIC X(60).
           05  ADJP-BROKER-REF            PIC X(14).
           05  ADJP-REMARKS               PIC X(120).
           05  ADJP-CARGO-CLASS           PIC X(4).
           05  ADJP-STATUS-CODE           PIC X(3).
           05  ADJP-PERIL-CODE            PIC X(4).
           05  ADJP-FILLER          PIC X(18).
