      * ==================================================================
      * COPYBOOK : CANI01K6 - APAC INLAND CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANI01K6.
           05  CANI-REC-TYPE        PIC X(2).
           05  CANI-CANCELLATION-NO       PIC X(12).
           05  CANI-INLAND-REF            PIC X(16).
           05  CANI-TREATY-REF            PIC X(12).
           05  CANI-APPROVED-FLAG         PIC X.
           05  CANI-QUANTITY              PIC S9(9) COMP.
           05  CANI-CONTACT-EMAIL         PIC X(80).
           05  CANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANI-COUNTRY-CODE          PIC X(2).
           05  CANI-CARGO-CLASS           PIC X(4).
           05  CANI-INSURED-NAME          PIC X(60).
           05  CANI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANI-FILLER          PIC X(22).
