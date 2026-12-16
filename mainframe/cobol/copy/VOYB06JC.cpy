      * ==================================================================
      * COPYBOOK : VOYB06JC - AMER1BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB06JC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(12).
           05  VOYB-CONTACT-EMAIL         PIC X(80).
           05  VOYB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYB-CARGO-CLASS           PIC X(4).
           05  VOYB-SURVEYOR-REF          PIC X(12).
           05  VOYB-PORT-OF-LOADING       PIC X(5).
           05  VOYB-LINE-COUNT            PIC S9(9) COMP.
           05  VOYB-UPDATED-TS            PIC X(26).
           05  VOYB-FILLER          PIC X(16).
