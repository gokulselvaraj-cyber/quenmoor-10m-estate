      * ==================================================================
      * COPYBOOK : DEPT07PL - IBERIA1TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT07PL.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(12).
           05  DEPT-CONTACT-EMAIL         PIC X(80).
           05  DEPT-REMARKS               PIC X(120).
           05  DEPT-INSURED-NAME          PIC X(60).
           05  DEPT-CARGO-CLASS           PIC X(4).
           05  DEPT-CREATED-BY            PIC X(12).
           05  DEPT-CREATED-TS            PIC X(26).
           05  DEPT-LIEN-FLAG             PIC X.
           05  DEPT-CURRENCY-CODE         PIC X(3).
           05  DEPT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPT-FILLER          PIC X(25).
