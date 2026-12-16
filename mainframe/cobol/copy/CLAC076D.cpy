      * ==================================================================
      * COPYBOOK : CLAC076D - NORDIC1CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC076D.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(16).
           05  CLAC-QUANTITY              PIC S9(9) COMP.
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-CONTACT-EMAIL         PIC X(80).
           05  CLAC-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAC-CARGO-CLASS           PIC X(4).
           05  CLAC-PORT-OF-LOADING       PIC X(5).
           05  CLAC-CREATED-TS            PIC X(26).
           05  CLAC-FILLER          PIC X(29).
