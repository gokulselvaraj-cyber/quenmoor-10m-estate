      * ==================================================================
      * COPYBOOK : POLO03UC - GULF OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO03UC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(10).
           05  POLO-LIEN-FLAG             PIC X.
           05  POLO-CARGO-CLASS           PIC X(4).
           05  POLO-QUANTITY              PIC S9(9) COMP.
           05  POLO-SURVEYOR-REF          PIC X(12).
           05  POLO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLO-CONTACT-EMAIL         PIC X(80).
           05  POLO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLO-APPROVED-FLAG         PIC X.
           05  POLO-COUNTRY-CODE          PIC X(2).
           05  POLO-FILLER          PIC X(28).
