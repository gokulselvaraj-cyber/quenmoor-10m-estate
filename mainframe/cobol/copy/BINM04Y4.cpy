      * ==================================================================
      * COPYBOOK : BINM04Y4 - LEVANT MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM04Y4.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(10).
           05  BINM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINM-VOYAGE-REF            PIC X(16).
           05  BINM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINM-EXPIRY-DATE           PIC 9(8).
           05  BINM-EXPIRY-DATE-R REDEFINES BINM-EXPIRY-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-CONTACT-EMAIL         PIC X(80).
           05  BINM-UPDATED-TS            PIC X(26).
           05  BINM-SETTLEMENT-DATE       PIC 9(8).
           05  BINM-SETTLEMENT-DATE-R REDEFINES BINM-SETTLEMENT-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-FILLER          PIC X(20).
