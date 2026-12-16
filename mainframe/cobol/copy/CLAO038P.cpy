      * ==================================================================
      * COPYBOOK : CLAO038P - IBERIA OFFSHORE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO038P.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAIM-NO              PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(16).
           05  CLAO-LIEN-FLAG             PIC X.
           05  CLAO-VOYAGE-REF            PIC X(16).
           05  CLAO-QUANTITY              PIC S9(9) COMP.
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-CARGO-CLASS           PIC X(4).
           05  CLAO-REMARKS               PIC X(120).
           05  CLAO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAO-STATUS-CODE           PIC X(3).
           05  CLAO-APPROVED-FLAG         PIC X.
           05  CLAO-COUNTRY-CODE          PIC X(2).
           05  CLAO-INSURED-NAME          PIC X(60).
           05  CLAO-FILLER          PIC X(17).
