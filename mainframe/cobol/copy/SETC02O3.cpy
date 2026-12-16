      * ==================================================================
      * COPYBOOK : SETC02O3 - NORDIC CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC02O3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(16).
           05  SETC-CONTACT-EMAIL         PIC X(80).
           05  SETC-SURVEYOR-REF          PIC X(12).
           05  SETC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETC-LINE-COUNT            PIC S9(9) COMP.
           05  SETC-COUNTRY-CODE          PIC X(2).
           05  SETC-LIEN-FLAG             PIC X.
           05  SETC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETC-VESSEL-NAME           PIC X(40).
           05  SETC-REMARKS               PIC X(120).
           05  SETC-QUANTITY              PIC S9(9) COMP.
           05  SETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETC-FILLER          PIC X(19).
