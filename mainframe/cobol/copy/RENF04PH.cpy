      * ==================================================================
      * COPYBOOK : RENF04PH - LEVANT FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF04PH.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(12).
           05  RENF-CONTACT-EMAIL         PIC X(80).
           05  RENF-PRIORITY              PIC S9(9) COMP.
           05  RENF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENF-FILLER          PIC X(21).
