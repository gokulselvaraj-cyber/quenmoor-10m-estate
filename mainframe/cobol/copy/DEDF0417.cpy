      * ==================================================================
      * COPYBOOK : DEDF0417 - BALTIC FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF0417.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(12).
           05  DEDF-VESSEL-NAME           PIC X(40).
           05  DEDF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDF-PERIL-CODE            PIC X(4).
           05  DEDF-CREATED-BY            PIC X(12).
           05  DEDF-LINE-COUNT            PIC S9(9) COMP.
           05  DEDF-CARGO-CLASS           PIC X(4).
           05  DEDF-APPROVED-FLAG         PIC X.
           05  DEDF-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDF-QUANTITY              PIC S9(9) COMP.
           05  DEDF-BROKER-REF            PIC X(14).
           05  DEDF-FILLER          PIC X(35).
