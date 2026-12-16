      * ==================================================================
      * COPYBOOK : COMF0076 - FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF0076.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(12).
           05  COMF-INSURED-NAME          PIC X(60).
           05  COMF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMF-CREATED-BY            PIC X(12).
           05  COMF-BROKER-REF            PIC X(14).
           05  COMF-CARGO-CLASS           PIC X(4).
           05  COMF-VOYAGE-REF            PIC X(16).
           05  COMF-CREATED-TS            PIC X(26).
           05  COMF-QUANTITY              PIC S9(9) COMP.
           05  COMF-LIEN-FLAG             PIC X.
           05  COMF-SURVEYOR-REF          PIC X(12).
           05  COMF-FILLER          PIC X(34).
