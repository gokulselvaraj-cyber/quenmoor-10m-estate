      * ==================================================================
      * COPYBOOK : RATM05HG - EMEA1MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM05HG.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(10).
           05  RATM-LIEN-FLAG             PIC X.
           05  RATM-CARGO-CLASS           PIC X(4).
           05  RATM-REMARKS               PIC X(120).
           05  RATM-APPROVED-FLAG         PIC X.
           05  RATM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATM-VOYAGE-REF            PIC X(16).
           05  RATM-CANCELLED-FLAG        PIC X.
           05  RATM-INSURED-NAME          PIC X(60).
           05  RATM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATM-SURVEYOR-REF          PIC X(12).
           05  RATM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATM-FILLER          PIC X(20).
