      * ==================================================================
      * COPYBOOK : EXCP040R - BALTIC PROJECT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP040R.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCESS-NO             PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(16).
           05  EXCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCP-QUANTITY              PIC S9(9) COMP.
           05  EXCP-CANCELLED-FLAG        PIC X.
           05  EXCP-CONTACT-EMAIL         PIC X(80).
           05  EXCP-TREATY-REF            PIC X(12).
           05  EXCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCP-FILLER          PIC X(19).
