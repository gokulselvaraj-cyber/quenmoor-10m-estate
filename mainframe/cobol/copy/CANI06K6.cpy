      * ==================================================================
      * COPYBOOK : CANI06K6 - AMER1INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI06K6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(16).
           05  CANI-TREATY-REF            PIC X(12).
           05  CANI-CONTACT-EMAIL         PIC X(80).
           05  CANI-LINE-COUNT            PIC S9(9) COMP.
           05  CANI-APPROVED-FLAG         PIC X.
           05  CANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CANI-QUANTITY              PIC S9(9) COMP.
           05  CANI-SURVEYOR-REF          PIC X(12).
           05  CANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-FILLER          PIC X(22).
