      * ==================================================================
      * COPYBOOK : BINL06SS - NORDIC1LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL06SS.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(16).
           05  BINL-QUANTITY              PIC S9(9) COMP.
           05  BINL-CANCELLED-FLAG        PIC X.
           05  BINL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINL-CREATED-BY            PIC X(12).
           05  BINL-CONTACT-EMAIL         PIC X(80).
           05  BINL-CURRENCY-CODE         PIC X(3).
           05  BINL-FILLER          PIC X(20).
