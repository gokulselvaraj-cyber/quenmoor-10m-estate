      * ==================================================================
      * COPYBOOK : ALLR02QA - NORDIC REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR02QA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(12).
           05  ALLR-QUANTITY              PIC S9(9) COMP.
           05  ALLR-VOYAGE-REF            PIC X(16).
           05  ALLR-COUNTRY-CODE          PIC X(2).
           05  ALLR-CREATED-BY            PIC X(12).
           05  ALLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLR-UPDATED-TS            PIC X(26).
           05  ALLR-APPROVED-FLAG         PIC X.
           05  ALLR-REMARKS               PIC X(120).
           05  ALLR-FILLER          PIC X(26).
