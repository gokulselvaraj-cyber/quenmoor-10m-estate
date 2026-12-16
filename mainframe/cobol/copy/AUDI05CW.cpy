      * ==================================================================
      * COPYBOOK : AUDI05CW - EMEA1INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI05CW.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(10).
           05  AUDI-LINE-COUNT            PIC S9(9) COMP.
           05  AUDI-CARGO-CLASS           PIC X(4).
           05  AUDI-CREATED-TS            PIC X(26).
           05  AUDI-PERIL-CODE            PIC X(4).
           05  AUDI-SURVEYOR-REF          PIC X(12).
           05  AUDI-LIEN-FLAG             PIC X.
           05  AUDI-CONTACT-EMAIL         PIC X(80).
           05  AUDI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDI-FILLER          PIC X(24).
