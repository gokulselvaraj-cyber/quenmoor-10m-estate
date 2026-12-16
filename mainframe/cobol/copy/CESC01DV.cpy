      * ==================================================================
      * COPYBOOK : CESC01DV - APAC CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC01DV.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(10).
           05  CESC-QUANTITY              PIC S9(9) COMP.
           05  CESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESC-CONTACT-EMAIL         PIC X(80).
           05  CESC-LIEN-FLAG             PIC X.
           05  CESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESC-PORT-OF-DISCHARGE     PIC X(5).
           05  CESC-VOYAGE-REF            PIC X(16).
           05  CESC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESC-CARGO-CLASS           PIC X(4).
           05  CESC-STATUS-CODE           PIC X(3).
           05  CESC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESC-FILLER          PIC X(35).
