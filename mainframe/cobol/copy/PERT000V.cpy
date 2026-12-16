      * ==================================================================
      * COPYBOOK : PERT000V - TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT000V.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(10).
           05  PERT-CREATED-BY            PIC X(12).
           05  PERT-PORT-OF-LOADING       PIC X(5).
           05  PERT-PERIL-CODE            PIC X(4).
           05  PERT-APPROVED-FLAG         PIC X.
           05  PERT-CREATED-TS            PIC X(26).
           05  PERT-VOYAGE-REF            PIC X(16).
           05  PERT-PRIORITY              PIC S9(9) COMP.
           05  PERT-CARGO-CLASS           PIC X(4).
           05  PERT-INSURED-NAME          PIC X(60).
           05  PERT-FILLER          PIC X(23).
