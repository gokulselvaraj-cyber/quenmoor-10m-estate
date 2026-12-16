      * ==================================================================
      * COPYBOOK : EXCB01IP - APAC BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB01IP.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(16).
           05  EXCB-CANCELLED-FLAG        PIC X.
           05  EXCB-CONTACT-EMAIL         PIC X(80).
           05  EXCB-INSURED-NAME          PIC X(60).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-PERIL-CODE            PIC X(4).
           05  EXCB-VOYAGE-REF            PIC X(16).
           05  EXCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCB-CARGO-CLASS           PIC X(4).
           05  EXCB-FILLER          PIC X(17).
