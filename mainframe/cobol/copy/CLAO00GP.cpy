      * ==================================================================
      * COPYBOOK : CLAO00GP - OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO00GP.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(10).
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-SURVEYOR-REF          PIC X(12).
           05  CLAO-PRIORITY              PIC S9(9) COMP.
           05  CLAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAO-QUANTITY              PIC S9(9) COMP.
           05  CLAO-LINE-COUNT            PIC S9(9) COMP.
           05  CLAO-UPDATED-TS            PIC X(26).
           05  CLAO-PERIL-CODE            PIC X(4).
           05  CLAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAO-FILLER          PIC X(17).
