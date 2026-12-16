      * ==================================================================
      * COPYBOOK : TREC04MW - LEVANT CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC04MW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(16).
           05  TREC-COUNTRY-CODE          PIC X(2).
           05  TREC-QUANTITY              PIC S9(9) COMP.
           05  TREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREC-CONTACT-EMAIL         PIC X(80).
           05  TREC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREC-CREATED-TS            PIC X(26).
           05  TREC-FILLER          PIC X(24).
