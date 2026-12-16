      * ==================================================================
      * COPYBOOK : POLC03W0 - BALTIC CARGO POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLC03W0.
           05  POLC-REC-TYPE        PIC X(2).
           05  POLC-POLICY-NO             PIC X(12).
           05  POLC-CARGO-REF             PIC X(10).
           05  POLC-APPROVED-FLAG         PIC X.
           05  POLC-CARGO-CLASS           PIC X(4).
           05  POLC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLC-STATUS-CODE           PIC X(3).
           05  POLC-CONTACT-EMAIL         PIC X(80).
           05  POLC-COUNTRY-CODE          PIC X(2).
           05  POLC-VESSEL-NAME           PIC X(40).
           05  POLC-FILLER          PIC X(16).
