      * ==================================================================
      * COPYBOOK : JOUB05CE - EMEA1BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB05CE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(12).
           05  JOUB-CREATED-BY            PIC X(12).
           05  JOUB-CONTACT-EMAIL         PIC X(80).
           05  JOUB-LINE-COUNT            PIC S9(9) COMP.
           05  JOUB-LIEN-FLAG             PIC X.
           05  JOUB-INSURED-NAME          PIC X(60).
           05  JOUB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUB-CARGO-CLASS           PIC X(4).
           05  JOUB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUB-VOYAGE-REF            PIC X(16).
           05  JOUB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUB-FILLER          PIC X(30).
