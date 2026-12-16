      * ==================================================================
      * COPYBOOK : VOYB00FC - BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB00FC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(16).
           05  VOYB-CANCELLED-FLAG        PIC X.
           05  VOYB-SETTLEMENT-DATE       PIC 9(8).
           05  VOYB-SETTLEMENT-DATE-R REDEFINES VOYB-SETTLEMENT-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYB-SURVEYOR-REF          PIC X(12).
           05  VOYB-REMARKS               PIC X(120).
           05  VOYB-LINE-COUNT            PIC S9(9) COMP.
           05  VOYB-CONTACT-EMAIL         PIC X(80).
           05  VOYB-TREATY-REF            PIC X(12).
           05  VOYB-FILLER          PIC X(16).
