      * ==================================================================
      * COPYBOOK : RECC06RB - NORDIC1CARGO RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC06RB.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECONCILIATION-NO     PIC X(12).
           05  RECC-CARGO-REF             PIC X(12).
           05  RECC-TREATY-REF            PIC X(12).
           05  RECC-PRIORITY              PIC S9(9) COMP.
           05  RECC-APPROVED-FLAG         PIC X.
           05  RECC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-BROKER-REF            PIC X(14).
           05  RECC-COUNTRY-CODE          PIC X(2).
           05  RECC-CONTACT-EMAIL         PIC X(80).
           05  RECC-FILLER          PIC X(39).
