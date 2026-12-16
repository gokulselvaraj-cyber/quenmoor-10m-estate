      * ==================================================================
      * COPYBOOK : RATC05Y4 - APAC1CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC05Y4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(10).
           05  RATC-TREATY-REF            PIC X(12).
           05  RATC-CANCELLED-FLAG        PIC X.
           05  RATC-BROKER-REF            PIC X(14).
           05  RATC-CREATED-BY            PIC X(12).
           05  RATC-LIEN-FLAG             PIC X.
           05  RATC-PERIL-CODE            PIC X(4).
           05  RATC-REMARKS               PIC X(120).
           05  RATC-FILLER          PIC X(20).
