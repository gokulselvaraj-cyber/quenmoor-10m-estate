      * ==================================================================
      * COPYBOOK : RECC067B - AMER1CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC067B.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-PORT-OF-LOADING       PIC X(5).
           05  RECC-VOYAGE-REF            PIC X(16).
           05  RECC-CREATED-BY            PIC X(12).
           05  RECC-CONTACT-EMAIL         PIC X(80).
           05  RECC-CARGO-CLASS           PIC X(4).
           05  RECC-VESSEL-NAME           PIC X(40).
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-UPDATED-TS            PIC X(26).
           05  RECC-FILLER          PIC X(39).
