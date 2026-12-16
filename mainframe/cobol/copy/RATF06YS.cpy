      * ==================================================================
      * COPYBOOK : RATF06YS - NORDIC1FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF06YS.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(16).
           05  RATF-VESSEL-NAME           PIC X(40).
           05  RATF-CREATED-TS            PIC X(26).
           05  RATF-QUANTITY              PIC S9(9) COMP.
           05  RATF-CANCELLED-FLAG        PIC X.
           05  RATF-PRIORITY              PIC S9(9) COMP.
           05  RATF-UPDATED-TS            PIC X(26).
           05  RATF-INSURED-NAME          PIC X(60).
           05  RATF-FILLER          PIC X(20).
