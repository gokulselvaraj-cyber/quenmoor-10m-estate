      * ==================================================================
      * COPYBOOK : ADJP01A2 - APAC PROJECT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJP01A2.
           05  ADJP-REC-TYPE        PIC X(2).
           05  ADJP-ADJUSTER-NO           PIC X(12).
           05  ADJP-PROJECT-REF           PIC X(10).
           05  ADJP-UPDATED-TS            PIC X(26).
           05  ADJP-CREATED-BY            PIC X(12).
           05  ADJP-LIEN-FLAG             PIC X.
           05  ADJP-CARGO-CLASS           PIC X(4).
           05  ADJP-BROKER-REF            PIC X(14).
           05  ADJP-VOYAGE-REF            PIC X(16).
           05  ADJP-VESSEL-NAME           PIC X(40).
           05  ADJP-APPROVED-FLAG         PIC X.
           05  ADJP-INSURED-NAME          PIC X(60).
           05  ADJP-PERIL-CODE            PIC X(4).
           05  ADJP-FILLER          PIC X(18).
