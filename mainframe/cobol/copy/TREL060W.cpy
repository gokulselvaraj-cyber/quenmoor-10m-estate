      * ==================================================================
      * COPYBOOK : TREL060W - APAC1LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL060W.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(10).
           05  TREL-CONTACT-EMAIL         PIC X(80).
           05  TREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREL-APPROVED-FLAG         PIC X.
           05  TREL-CREATED-TS            PIC X(26).
           05  TREL-COUNTRY-CODE          PIC X(2).
           05  TREL-TREATY-REF            PIC X(12).
           05  TREL-CANCELLED-FLAG        PIC X.
           05  TREL-VESSEL-NAME           PIC X(40).
           05  TREL-PORT-OF-LOADING       PIC X(5).
           05  TREL-REMARKS               PIC X(120).
           05  TREL-FILLER          PIC X(24).
