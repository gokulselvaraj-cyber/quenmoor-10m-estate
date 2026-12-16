      * ==================================================================
      * COPYBOOK : ENDB06UT - NORDIC1BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB06UT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(10).
           05  ENDB-CREATED-BY            PIC X(12).
           05  ENDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDB-SURVEYOR-REF          PIC X(12).
           05  ENDB-CARGO-CLASS           PIC X(4).
           05  ENDB-REMARKS               PIC X(120).
           05  ENDB-LIEN-FLAG             PIC X.
           05  ENDB-APPROVED-FLAG         PIC X.
           05  ENDB-FILLER          PIC X(21).
