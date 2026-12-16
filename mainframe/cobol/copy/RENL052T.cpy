      * ==================================================================
      * COPYBOOK : RENL052T - EMEA1LIABILITY RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENL052T.
           05  RENL-REC-TYPE        PIC X(2).
           05  RENL-RENEWAL-NO            PIC X(12).
           05  RENL-LIABILITY-REF         PIC X(10).
           05  RENL-PORT-OF-DISCHARGE     PIC X(5).
           05  RENL-CARGO-CLASS           PIC X(4).
           05  RENL-QUANTITY              PIC S9(9) COMP.
           05  RENL-LIEN-FLAG             PIC X.
           05  RENL-CONTACT-EMAIL         PIC X(80).
           05  RENL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENL-PORT-OF-LOADING       PIC X(5).
           05  RENL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENL-CREATED-BY            PIC X(12).
           05  RENL-FILLER          PIC X(21).
