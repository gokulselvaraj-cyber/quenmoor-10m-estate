      * ==================================================================
      * COPYBOOK : AUDL02PW - NORDIC LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL02PW.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(12).
           05  AUDL-SURVEYOR-REF          PIC X(12).
           05  AUDL-CARGO-CLASS           PIC X(4).
           05  AUDL-CONTACT-EMAIL         PIC X(80).
           05  AUDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDL-QUANTITY              PIC S9(9) COMP.
           05  AUDL-FILLER          PIC X(36).
