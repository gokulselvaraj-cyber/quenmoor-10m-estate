      * ==================================================================
      * COPYBOOK : QUOC024Q - AMER CARGO QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOC024Q.
           05  QUOC-REC-TYPE        PIC X(2).
           05  QUOC-QUOTE-NO              PIC X(12).
           05  QUOC-CARGO-REF             PIC X(16).
           05  QUOC-CANCELLED-FLAG        PIC X.
           05  QUOC-APPROVED-FLAG         PIC X.
           05  QUOC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOC-INSURED-NAME          PIC X(60).
           05  QUOC-PRIORITY              PIC S9(9) COMP.
           05  QUOC-BROKER-REF            PIC X(14).
           05  QUOC-COUNTRY-CODE          PIC X(2).
           05  QUOC-QUANTITY              PIC S9(9) COMP.
           05  QUOC-VOYAGE-REF            PIC X(16).
           05  QUOC-LIEN-FLAG             PIC X.
           05  QUOC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOC-FILLER          PIC X(18).
