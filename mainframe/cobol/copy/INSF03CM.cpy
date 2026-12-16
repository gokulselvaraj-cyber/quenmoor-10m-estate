      * ==================================================================
      * COPYBOOK : INSF03CM - GULF FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF03CM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(12).
           05  INSF-CARGO-CLASS           PIC X(4).
           05  INSF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-CANCELLED-FLAG        PIC X.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-REMARKS               PIC X(120).
           05  INSF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-CONTACT-EMAIL         PIC X(80).
           05  INSF-PERIL-CODE            PIC X(4).
           05  INSF-FILLER          PIC X(38).
