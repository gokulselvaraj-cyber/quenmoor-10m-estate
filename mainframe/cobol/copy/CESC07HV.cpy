      * ==================================================================
      * COPYBOOK : CESC07HV - IBERIA1CARGO CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESC07HV.
           05  CESC-REC-TYPE        PIC X(2).
           05  CESC-CESSION-NO            PIC X(12).
           05  CESC-CARGO-REF             PIC X(16).
           05  CESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESC-LINE-COUNT            PIC S9(9) COMP.
           05  CESC-CREATED-BY            PIC X(12).
           05  CESC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESC-CURRENCY-CODE         PIC X(3).
           05  CESC-SETTLEMENT-DATE       PIC 9(8).
           05  CESC-SETTLEMENT-DATE-R REDEFINES CESC-SETTLEMENT-DATE.
               10  CESC-YYYY  PIC 9(4).
               10  CESC-MM    PIC 99.
               10  CESC-DD    PIC 99.
           05  CESC-CONTACT-EMAIL         PIC X(80).
           05  CESC-TREATY-REF            PIC X(12).
           05  CESC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESC-QUANTITY              PIC S9(9) COMP.
           05  CESC-VESSEL-NAME           PIC X(40).
           05  CESC-APPROVED-FLAG         PIC X.
           05  CESC-FILLER          PIC X(35).
