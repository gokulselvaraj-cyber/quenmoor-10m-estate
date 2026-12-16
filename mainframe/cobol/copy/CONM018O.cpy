      * ==================================================================
      * COPYBOOK : CONM018O - APAC MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM018O.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(12).
           05  CONM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONM-CREATED-BY            PIC X(12).
           05  CONM-SURVEYOR-REF          PIC X(12).
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-VOYAGE-REF            PIC X(16).
           05  CONM-REMARKS               PIC X(120).
           05  CONM-APPROVED-FLAG         PIC X.
           05  CONM-CARGO-CLASS           PIC X(4).
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-FILLER          PIC X(16).
