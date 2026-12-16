      * ==================================================================
      * COPYBOOK : CESC04PV - LEVANT CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC04PV.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(12).
           05  CESC-TREATY-REF            PIC X(12).
           05  CESC-CARGO-CLASS           PIC X(4).
           05  CESC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESC-CONTACT-EMAIL         PIC X(80).
           05  CESC-COUNTRY-CODE          PIC X(2).
           05  CESC-VOYAGE-REF            PIC X(16).
           05  CESC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESC-REMARKS               PIC X(120).
           05  CESC-CANCELLED-FLAG        PIC X.
           05  CESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESC-FILLER          PIC X(35).
