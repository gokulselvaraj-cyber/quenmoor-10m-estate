      * ==================================================================
      * COPYBOOK : LINC06FI - AMER1CARGO LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINC06FI.
           05  LINC-REC-TYPE        PIC X(2).
           05  LINC-LINESLIP-NO           PIC X(12).
           05  LINC-CARGO-REF             PIC X(16).
           05  LINC-CONTACT-EMAIL         PIC X(80).
           05  LINC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINC-STATUS-CODE           PIC X(3).
           05  LINC-CANCELLED-FLAG        PIC X.
           05  LINC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINC-UPDATED-TS            PIC X(26).
           05  LINC-COUNTRY-CODE          PIC X(2).
           05  LINC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINC-SURVEYOR-REF          PIC X(12).
           05  LINC-SETTLEMENT-DATE       PIC 9(8).
           05  LINC-SETTLEMENT-DATE-R REDEFINES LINC-SETTLEMENT-DATE.
               10  LINC-YYYY  PIC 9(4).
               10  LINC-MM    PIC 99.
               10  LINC-DD    PIC 99.
           05  LINC-FILLER          PIC X(22).
