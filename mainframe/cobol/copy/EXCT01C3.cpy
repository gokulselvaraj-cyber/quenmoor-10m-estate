      * ==================================================================
      * COPYBOOK : EXCT01C3 - APAC TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT01C3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(16).
           05  EXCT-BROKER-REF            PIC X(14).
           05  EXCT-TREATY-REF            PIC X(12).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-LINE-COUNT            PIC S9(9) COMP.
           05  EXCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCT-SURVEYOR-REF          PIC X(12).
           05  EXCT-FILLER          PIC X(19).
