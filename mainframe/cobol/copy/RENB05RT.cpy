      * ==================================================================
      * COPYBOOK : RENB05RT - APAC1BROKER RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENB05RT.
           05  RENB-REC-TYPE        PIC X(2).
           05  RENB-RENEWAL-NO            PIC X(12).
           05  RENB-BROKER-REF            PIC X(10).
           05  RENB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENB-CONTACT-EMAIL         PIC X(80).
           05  RENB-VESSEL-NAME           PIC X(40).
           05  RENB-REMARKS               PIC X(120).
           05  RENB-CARGO-CLASS           PIC X(4).
           05  RENB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENB-PORT-OF-LOADING       PIC X(5).
           05  RENB-CREATED-BY            PIC X(12).
           05  RENB-INSURED-NAME          PIC X(60).
           05  RENB-FILLER          PIC X(33).
