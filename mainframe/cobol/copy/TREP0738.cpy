      * ==================================================================
      * COPYBOOK : TREP0738 - NORDIC1PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP0738.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(10).
           05  TREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREP-LINE-COUNT            PIC S9(9) COMP.
           05  TREP-APPROVED-FLAG         PIC X.
           05  TREP-SURVEYOR-REF          PIC X(12).
           05  TREP-CURRENCY-CODE         PIC X(3).
           05  TREP-CONTACT-EMAIL         PIC X(80).
           05  TREP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREP-COUNTRY-CODE          PIC X(2).
           05  TREP-FILLER          PIC X(36).
