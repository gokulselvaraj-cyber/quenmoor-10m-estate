      * ==================================================================
      * COPYBOOK : ACCF051A - EMEA1FLEET ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCF051A.
           05  ACCF-REC-TYPE        PIC X(2).
           05  ACCF-ACCUMULATION-NO       PIC X(12).
           05  ACCF-FLEET-REF             PIC X(12).
           05  ACCF-SURVEYOR-REF          PIC X(12).
           05  ACCF-CANCELLED-FLAG        PIC X.
           05  ACCF-CREATED-TS            PIC X(26).
           05  ACCF-APPROVED-FLAG         PIC X.
           05  ACCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCF-PORT-OF-LOADING       PIC X(5).
           05  ACCF-CARGO-CLASS           PIC X(4).
           05  ACCF-LIEN-FLAG             PIC X.
           05  ACCF-FILLER          PIC X(38).
