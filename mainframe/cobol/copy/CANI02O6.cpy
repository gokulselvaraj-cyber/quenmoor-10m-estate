      * ==================================================================
      * COPYBOOK : CANI02O6 - NORDIC INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI02O6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(10).
           05  CANI-CONTACT-EMAIL         PIC X(80).
           05  CANI-COUNTRY-CODE          PIC X(2).
           05  CANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANI-CARGO-CLASS           PIC X(4).
           05  CANI-QUANTITY              PIC S9(9) COMP.
           05  CANI-SURVEYOR-REF          PIC X(12).
           05  CANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANI-LINE-COUNT            PIC S9(9) COMP.
           05  CANI-FILLER          PIC X(22).
