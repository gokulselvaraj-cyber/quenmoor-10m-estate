      * ==================================================================
      * COPYBOOK : DOCC078O - IBERIA1CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC078O.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(12).
           05  DOCC-LINE-COUNT            PIC S9(9) COMP.
           05  DOCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCC-SURVEYOR-REF          PIC X(12).
           05  DOCC-QUANTITY              PIC S9(9) COMP.
           05  DOCC-BROKER-REF            PIC X(14).
           05  DOCC-TREATY-REF            PIC X(12).
           05  DOCC-CONTACT-EMAIL         PIC X(80).
           05  DOCC-APPROVED-FLAG         PIC X.
           05  DOCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-SETTLEMENT-DATE       PIC 9(8).
           05  DOCC-SETTLEMENT-DATE-R REDEFINES DOCC-SETTLEMENT-DATE.
               10  DOCC-YYYY  PIC 9(4).
               10  DOCC-MM    PIC 99.
               10  DOCC-DD    PIC 99.
           05  DOCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DOCC-FILLER          PIC X(16).
