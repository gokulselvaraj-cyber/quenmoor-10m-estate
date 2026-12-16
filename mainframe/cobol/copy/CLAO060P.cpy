      * ==================================================================
      * COPYBOOK : CLAO060P - APAC1OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO060P.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-PRIORITY              PIC S9(9) COMP.
           05  CLAO-COUNTRY-CODE          PIC X(2).
           05  CLAO-CANCELLED-FLAG        PIC X.
           05  CLAO-CREATED-BY            PIC X(12).
           05  CLAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAO-FILLER          PIC X(17).
