      * ==================================================================
      * COPYBOOK : CLAM07TP - GULF1MARINE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM07TP.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAIM-NO              PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-CARGO-CLASS           PIC X(4).
           05  CLAM-CREATED-BY            PIC X(12).
           05  CLAM-SURVEYOR-REF          PIC X(12).
           05  CLAM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAM-CONTACT-EMAIL         PIC X(80).
           05  CLAM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-FILLER          PIC X(29).
