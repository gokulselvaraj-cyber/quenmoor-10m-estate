      * ==================================================================
      * COPYBOOK : EXPI01F9 - APAC INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI01F9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(12).
           05  EXPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPI-CURRENCY-CODE         PIC X(3).
           05  EXPI-CONTACT-EMAIL         PIC X(80).
           05  EXPI-CREATED-BY            PIC X(12).
           05  EXPI-CANCELLED-FLAG        PIC X.
           05  EXPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPI-FILLER          PIC X(37).
