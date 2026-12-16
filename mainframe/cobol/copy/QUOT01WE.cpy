      * ==================================================================
      * COPYBOOK : QUOT01WE - AMER TRANSIT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOT01WE.
           05  QUOT-REC-TYPE        PIC X(2).
           05  QUOT-QUOTE-NO              PIC X(12).
           05  QUOT-TRANSIT-REF           PIC X(10).
           05  QUOT-CREATED-BY            PIC X(12).
           05  QUOT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOT-CARGO-CLASS           PIC X(4).
           05  QUOT-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOT-LINE-COUNT            PIC S9(9) COMP.
           05  QUOT-CONTACT-EMAIL         PIC X(80).
           05  QUOT-UPDATED-TS            PIC X(26).
           05  QUOT-FILLER          PIC X(30).
