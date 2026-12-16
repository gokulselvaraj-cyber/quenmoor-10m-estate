      * ==================================================================
      * COPYBOOK : CLAI07VD - GULF1INLAND CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI07VD.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAIM-NO              PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-APPROVED-FLAG         PIC X.
           05  CLAI-VOYAGE-REF            PIC X(16).
           05  CLAI-COUNTRY-CODE          PIC X(2).
           05  CLAI-PRIORITY              PIC S9(9) COMP.
           05  CLAI-EXPIRY-DATE           PIC 9(8).
           05  CLAI-EXPIRY-DATE-R REDEFINES CLAI-EXPIRY-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAI-UPDATED-TS            PIC X(26).
           05  CLAI-FILLER          PIC X(17).
