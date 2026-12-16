      * ==================================================================
      * COPYBOOK : AUDL05HW - EMEA1LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL05HW.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(10).
           05  AUDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDL-CARGO-CLASS           PIC X(4).
           05  AUDL-CREATED-TS            PIC X(26).
           05  AUDL-CONTACT-EMAIL         PIC X(80).
           05  AUDL-CREATED-BY            PIC X(12).
           05  AUDL-SURVEYOR-REF          PIC X(12).
           05  AUDL-PORT-OF-LOADING       PIC X(5).
           05  AUDL-FILLER          PIC X(36).
