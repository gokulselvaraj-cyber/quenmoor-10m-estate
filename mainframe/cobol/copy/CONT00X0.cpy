      * ==================================================================
      * COPYBOOK : CONT00X0 - EMEA TRANSIT CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT00X0.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONDITION-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(12).
           05  CONT-LIEN-FLAG             PIC X.
           05  CONT-APPROVED-FLAG         PIC X.
           05  CONT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONT-CARGO-CLASS           PIC X(4).
           05  CONT-CREATED-BY            PIC X(12).
           05  CONT-TREATY-REF            PIC X(12).
           05  CONT-SURVEYOR-REF          PIC X(12).
           05  CONT-PORT-OF-LOADING       PIC X(5).
           05  CONT-LINE-COUNT            PIC S9(9) COMP.
           05  CONT-FILLER          PIC X(28).
