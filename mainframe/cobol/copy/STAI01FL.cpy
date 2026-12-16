      * ==================================================================
      * COPYBOOK : STAI01FL - APAC INLAND STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAI01FL.
           05  STAI-REC-TYPE        PIC X(2).
           05  STAI-STATEMENT-NO          PIC X(12).
           05  STAI-INLAND-REF            PIC X(10).
           05  STAI-PORT-OF-DISCHARGE     PIC X(5).
           05  STAI-VESSEL-NAME           PIC X(40).
           05  STAI-LIEN-FLAG             PIC X.
           05  STAI-PRIORITY              PIC S9(9) COMP.
           05  STAI-UPDATED-TS            PIC X(26).
           05  STAI-CANCELLED-FLAG        PIC X.
           05  STAI-COUNTRY-CODE          PIC X(2).
           05  STAI-FILLER          PIC X(25).
