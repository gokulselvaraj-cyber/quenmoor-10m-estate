      * ==================================================================
      * COPYBOOK : CONO07AM - IBERIA1OFFSHORE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONO07AM.
           05  CONO-REC-TYPE        PIC X(2).
           05  CONO-CONTAINER-NO          PIC X(12).
           05  CONO-OFFSHORE-REF          PIC X(16).
           05  CONO-PORT-OF-DISCHARGE     PIC X(5).
           05  CONO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONO-CARGO-CLASS           PIC X(4).
           05  CONO-QUANTITY              PIC S9(9) COMP.
           05  CONO-LINE-COUNT            PIC S9(9) COMP.
           05  CONO-REMARKS               PIC X(120).
           05  CONO-VOYAGE-REF            PIC X(16).
           05  CONO-CREATED-TS            PIC X(26).
           05  CONO-FILLER          PIC X(38).
