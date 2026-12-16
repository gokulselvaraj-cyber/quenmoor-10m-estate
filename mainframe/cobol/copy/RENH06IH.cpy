      * ==================================================================
      * COPYBOOK : RENH06IH - AMER1HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH06IH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(12).
           05  RENH-CONTACT-EMAIL         PIC X(80).
           05  RENH-TREATY-REF            PIC X(12).
           05  RENH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENH-CARGO-CLASS           PIC X(4).
           05  RENH-QUANTITY              PIC S9(9) COMP.
           05  RENH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENH-CANCELLED-FLAG        PIC X.
           05  RENH-LINE-COUNT            PIC S9(9) COMP.
           05  RENH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENH-FILLER          PIC X(33).
