      * ==================================================================
      * COPYBOOK : POLP01CC - APAC PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP01CC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(12).
           05  POLP-CONTACT-EMAIL         PIC X(80).
           05  POLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLP-INSURED-NAME          PIC X(60).
           05  POLP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLP-CANCELLED-FLAG        PIC X.
           05  POLP-REMARKS               PIC X(120).
           05  POLP-APPROVED-FLAG         PIC X.
           05  POLP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLP-SETTLEMENT-DATE       PIC 9(8).
           05  POLP-SETTLEMENT-DATE-R REDEFINES POLP-SETTLEMENT-DATE.
               10  POLP-YYYY  PIC 9(4).
               10  POLP-MM    PIC 99.
               10  POLP-DD    PIC 99.
           05  POLP-FILLER          PIC X(28).
