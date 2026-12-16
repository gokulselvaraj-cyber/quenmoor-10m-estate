      * ==================================================================
      * COPYBOOK : COVC04Q6 - LEVANT CARGO COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVC04Q6.
           05  COVC-REC-TYPE        PIC X(2).
           05  COVC-COVERAGE-NO           PIC X(12).
           05  COVC-CARGO-REF             PIC X(10).
           05  COVC-CARGO-CLASS           PIC X(4).
           05  COVC-PORT-OF-LOADING       PIC X(5).
           05  COVC-SURVEYOR-REF          PIC X(12).
           05  COVC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVC-PRIORITY              PIC S9(9) COMP.
           05  COVC-TREATY-REF            PIC X(12).
           05  COVC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVC-VESSEL-NAME           PIC X(40).
           05  COVC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVC-LINE-COUNT            PIC S9(9) COMP.
           05  COVC-CONTACT-EMAIL         PIC X(80).
           05  COVC-CURRENCY-CODE         PIC X(3).
           05  COVC-FILLER          PIC X(22).
