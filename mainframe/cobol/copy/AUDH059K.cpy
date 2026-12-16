      * ==================================================================
      * COPYBOOK : AUDH059K - EMEA1HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH059K.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(16).
           05  AUDH-CONTACT-EMAIL         PIC X(80).
           05  AUDH-LINE-COUNT            PIC S9(9) COMP.
           05  AUDH-SURVEYOR-REF          PIC X(12).
           05  AUDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-PERIL-CODE            PIC X(4).
           05  AUDH-CARGO-CLASS           PIC X(4).
           05  AUDH-CREATED-BY            PIC X(12).
           05  AUDH-FILLER          PIC X(24).
