      * ==================================================================
      * COPYBOOK : VESC04YP - LEVANT CARGO VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESC04YP.
           05  VESC-REC-TYPE        PIC X(2).
           05  VESC-VESSEL-NO             PIC X(12).
           05  VESC-CARGO-REF             PIC X(10).
           05  VESC-CANCELLED-FLAG        PIC X.
           05  VESC-CARGO-CLASS           PIC X(4).
           05  VESC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESC-APPROVED-FLAG         PIC X.
           05  VESC-SURVEYOR-REF          PIC X(12).
           05  VESC-COUNTRY-CODE          PIC X(2).
           05  VESC-CONTACT-EMAIL         PIC X(80).
           05  VESC-FILLER          PIC X(17).
