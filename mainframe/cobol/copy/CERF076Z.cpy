      * ==================================================================
      * COPYBOOK : CERF076Z - NORDIC1FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF076Z.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(12).
           05  CERF-PORT-OF-LOADING       PIC X(5).
           05  CERF-INSURED-NAME          PIC X(60).
           05  CERF-PRIORITY              PIC S9(9) COMP.
           05  CERF-CREATED-BY            PIC X(12).
           05  CERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERF-VOYAGE-REF            PIC X(16).
           05  CERF-APPROVED-FLAG         PIC X.
           05  CERF-FILLER          PIC X(27).
