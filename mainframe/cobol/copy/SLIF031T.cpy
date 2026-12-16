      * ==================================================================
      * COPYBOOK : SLIF031T - IBERIA FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF031T.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(12).
           05  SLIF-COUNTRY-CODE          PIC X(2).
           05  SLIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIF-CONTACT-EMAIL         PIC X(80).
           05  SLIF-VOYAGE-REF            PIC X(16).
           05  SLIF-CARGO-CLASS           PIC X(4).
           05  SLIF-LINE-COUNT            PIC S9(9) COMP.
           05  SLIF-STATUS-CODE           PIC X(3).
           05  SLIF-APPROVED-FLAG         PIC X.
           05  SLIF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIF-PRIORITY              PIC S9(9) COMP.
           05  SLIF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIF-CANCELLED-FLAG        PIC X.
           05  SLIF-FILLER          PIC X(33).
