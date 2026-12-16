      * ==================================================================
      * COPYBOOK : ACCO03EY - GULF OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO03EY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(10).
           05  ACCO-UPDATED-TS            PIC X(26).
           05  ACCO-REMARKS               PIC X(120).
           05  ACCO-CREATED-BY            PIC X(12).
           05  ACCO-CANCELLED-FLAG        PIC X.
           05  ACCO-TREATY-REF            PIC X(12).
           05  ACCO-LIEN-FLAG             PIC X.
           05  ACCO-INSURED-NAME          PIC X(60).
           05  ACCO-FILLER          PIC X(26).
