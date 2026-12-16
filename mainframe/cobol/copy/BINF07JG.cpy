      * ==================================================================
      * COPYBOOK : BINF07JG - IBERIA1FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF07JG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(10).
           05  BINF-LINE-COUNT            PIC S9(9) COMP.
           05  BINF-UPDATED-TS            PIC X(26).
           05  BINF-BROKER-REF            PIC X(14).
           05  BINF-CONTACT-EMAIL         PIC X(80).
           05  BINF-TREATY-REF            PIC X(12).
           05  BINF-APPROVED-FLAG         PIC X.
           05  BINF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINF-CARGO-CLASS           PIC X(4).
           05  BINF-SETTLEMENT-DATE       PIC 9(8).
           05  BINF-SETTLEMENT-DATE-R REDEFINES BINF-SETTLEMENT-DATE.
               10  BINF-YYYY  PIC 9(4).
               10  BINF-MM    PIC 99.
               10  BINF-DD    PIC 99.
           05  BINF-PRIORITY              PIC S9(9) COMP.
           05  BINF-CREATED-BY            PIC X(12).
           05  BINF-FILLER          PIC X(20).
