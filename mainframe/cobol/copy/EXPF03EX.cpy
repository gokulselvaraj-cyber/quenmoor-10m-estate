      * ==================================================================
      * COPYBOOK : EXPF03EX - GULF FLEET EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPF03EX.
           05  EXPF-REC-TYPE        PIC X(2).
           05  EXPF-EXPOSURE-NO           PIC X(12).
           05  EXPF-FLEET-REF             PIC X(12).
           05  EXPF-CREATED-BY            PIC X(12).
           05  EXPF-REMARKS               PIC X(120).
           05  EXPF-COUNTRY-CODE          PIC X(2).
           05  EXPF-TREATY-REF            PIC X(12).
           05  EXPF-LINE-COUNT            PIC S9(9) COMP.
           05  EXPF-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPF-INSURED-NAME          PIC X(60).
           05  EXPF-VESSEL-NAME           PIC X(40).
           05  EXPF-LIEN-FLAG             PIC X.
           05  EXPF-UPDATED-TS            PIC X(26).
           05  EXPF-FILLER          PIC X(25).
