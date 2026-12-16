      * ==================================================================
      * COPYBOOK : SETC0603 - APAC1CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC0603.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(12).
           05  SETC-LIEN-FLAG             PIC X.
           05  SETC-CARGO-CLASS           PIC X(4).
           05  SETC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETC-CONTACT-EMAIL         PIC X(80).
           05  SETC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETC-COUNTRY-CODE          PIC X(2).
           05  SETC-CREATED-TS            PIC X(26).
           05  SETC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-PORT-OF-LOADING       PIC X(5).
           05  SETC-STATUS-CODE           PIC X(3).
           05  SETC-FILLER          PIC X(19).
