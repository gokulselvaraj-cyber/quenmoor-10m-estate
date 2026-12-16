      * ==================================================================
      * COPYBOOK : EXCF03SD - GULF FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF03SD.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-PERIL-CODE            PIC X(4).
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-COUNTRY-CODE          PIC X(2).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-VOYAGE-REF            PIC X(16).
           05  EXCF-FILLER          PIC X(29).
