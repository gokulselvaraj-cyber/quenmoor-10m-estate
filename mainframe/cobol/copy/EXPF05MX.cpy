      * ==================================================================
      * COPYBOOK : EXPF05MX - APAC1FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF05MX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(12).
           05  EXPF-PERIL-CODE            PIC X(4).
           05  EXPF-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPF-REMARKS               PIC X(120).
           05  EXPF-VOYAGE-REF            PIC X(16).
           05  EXPF-VESSEL-NAME           PIC X(40).
           05  EXPF-LINE-COUNT            PIC S9(9) COMP.
           05  EXPF-APPROVED-FLAG         PIC X.
           05  EXPF-PORT-OF-LOADING       PIC X(5).
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-FILLER          PIC X(25).
