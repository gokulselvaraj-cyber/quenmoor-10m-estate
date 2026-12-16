      * ==================================================================
      * COPYBOOK : DEPF03YL - BALTIC FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF03YL.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(10).
           05  DEPF-CREATED-BY            PIC X(12).
           05  DEPF-CARGO-CLASS           PIC X(4).
           05  DEPF-CURRENCY-CODE         PIC X(3).
           05  DEPF-UPDATED-TS            PIC X(26).
           05  DEPF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPF-CONTACT-EMAIL         PIC X(80).
           05  DEPF-INSURED-NAME          PIC X(60).
           05  DEPF-LINE-COUNT            PIC S9(9) COMP.
           05  DEPF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPF-STATUS-CODE           PIC X(3).
           05  DEPF-SURVEYOR-REF          PIC X(12).
           05  DEPF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPF-FILLER          PIC X(37).
