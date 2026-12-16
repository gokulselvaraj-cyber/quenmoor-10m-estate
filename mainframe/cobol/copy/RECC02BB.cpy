      * ==================================================================
      * COPYBOOK : RECC02BB - NORDIC CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC02BB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-LIEN-FLAG             PIC X.
           05  RECC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECC-VOYAGE-REF            PIC X(16).
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-CONTACT-EMAIL         PIC X(80).
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-APPROVED-FLAG         PIC X.
           05  RECC-FILLER          PIC X(39).
