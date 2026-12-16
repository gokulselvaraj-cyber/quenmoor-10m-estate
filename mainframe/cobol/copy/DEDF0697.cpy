      * ==================================================================
      * COPYBOOK : DEDF0697 - AMER1FLEET DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDF0697.
           05  DEDF-REC-TYPE        PIC X(2).
           05  DEDF-DEDUCTIBLE-NO         PIC X(12).
           05  DEDF-FLEET-REF             PIC X(16).
           05  DEDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDF-SURVEYOR-REF          PIC X(12).
           05  DEDF-LINE-COUNT            PIC S9(9) COMP.
           05  DEDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDF-APPROVED-FLAG         PIC X.
           05  DEDF-TREATY-REF            PIC X(12).
           05  DEDF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDF-FILLER          PIC X(35).
