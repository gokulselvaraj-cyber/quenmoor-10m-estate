      * ==================================================================
      * COPYBOOK : POLB00F0 - BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB00F0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(16).
           05  POLB-STATUS-CODE           PIC X(3).
           05  POLB-CREATED-BY            PIC X(12).
           05  POLB-EXPIRY-DATE           PIC 9(8).
           05  POLB-EXPIRY-DATE-R REDEFINES POLB-EXPIRY-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-CONTACT-EMAIL         PIC X(80).
           05  POLB-PERIL-CODE            PIC X(4).
           05  POLB-QUANTITY              PIC S9(9) COMP.
           05  POLB-INSURED-NAME          PIC X(60).
           05  POLB-REMARKS               PIC X(120).
           05  POLB-LINE-COUNT            PIC S9(9) COMP.
           05  POLB-CARGO-CLASS           PIC X(4).
           05  POLB-FILLER          PIC X(28).
