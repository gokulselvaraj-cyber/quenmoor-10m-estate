      * ==================================================================
      * COPYBOOK : ENDL02TT - IBERIA LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL02TT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(10).
           05  ENDL-BROKER-REF            PIC X(14).
           05  ENDL-CANCELLED-FLAG        PIC X.
           05  ENDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDL-UPDATED-TS            PIC X(26).
           05  ENDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-CARGO-CLASS           PIC X(4).
           05  ENDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDL-CONTACT-EMAIL         PIC X(80).
           05  ENDL-APPROVED-FLAG         PIC X.
           05  ENDL-LIEN-FLAG             PIC X.
           05  ENDL-FILLER          PIC X(33).
