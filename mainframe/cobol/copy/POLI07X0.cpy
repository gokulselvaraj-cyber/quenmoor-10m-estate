      * ==================================================================
      * COPYBOOK : POLI07X0 - GULF1INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI07X0.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(12).
           05  POLI-LINE-COUNT            PIC S9(9) COMP.
           05  POLI-BROKER-REF            PIC X(14).
           05  POLI-INSURED-NAME          PIC X(60).
           05  POLI-COUNTRY-CODE          PIC X(2).
           05  POLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLI-VESSEL-NAME           PIC X(40).
           05  POLI-TREATY-REF            PIC X(12).
           05  POLI-CARGO-CLASS           PIC X(4).
           05  POLI-QUANTITY              PIC S9(9) COMP.
           05  POLI-APPROVED-FLAG         PIC X.
           05  POLI-FILLER          PIC X(28).
