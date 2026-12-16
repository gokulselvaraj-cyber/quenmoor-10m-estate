      * ==================================================================
      * COPYBOOK : TREC07EW - IBERIA1CARGO TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREC07EW.
           05  TREC-REC-TYPE        PIC X(2).
           05  TREC-TREATY-NO             PIC X(12).
           05  TREC-CARGO-REF             PIC X(16).
           05  TREC-VESSEL-NAME           PIC X(40).
           05  TREC-CARGO-CLASS           PIC X(4).
           05  TREC-REMARKS               PIC X(120).
           05  TREC-CONTACT-EMAIL         PIC X(80).
           05  TREC-SURVEYOR-REF          PIC X(12).
           05  TREC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREC-PORT-OF-LOADING       PIC X(5).
           05  TREC-PERIL-CODE            PIC X(4).
           05  TREC-INSURED-NAME          PIC X(60).
           05  TREC-LIEN-FLAG             PIC X.
           05  TREC-CANCELLED-FLAG        PIC X.
           05  TREC-FILLER          PIC X(24).
