      * ==================================================================
      * COPYBOOK : POLB04V0 - LEVANT BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB04V0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(12).
           05  POLB-SURVEYOR-REF          PIC X(12).
           05  POLB-COUNTRY-CODE          PIC X(2).
           05  POLB-CARGO-CLASS           PIC X(4).
           05  POLB-QUANTITY              PIC S9(9) COMP.
           05  POLB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLB-LIEN-FLAG             PIC X.
           05  POLB-VESSEL-NAME           PIC X(40).
           05  POLB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLB-FILLER          PIC X(28).
