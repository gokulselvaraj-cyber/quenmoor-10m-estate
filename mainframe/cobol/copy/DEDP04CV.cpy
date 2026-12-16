      * ==================================================================
      * COPYBOOK : DEDP04CV - BALTIC PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP04CV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(10).
           05  DEDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDP-CONTACT-EMAIL         PIC X(80).
           05  DEDP-SETTLEMENT-DATE       PIC 9(8).
           05  DEDP-SETTLEMENT-DATE-R REDEFINES DEDP-SETTLEMENT-DATE.
               10  DEDP-YYYY  PIC 9(4).
               10  DEDP-MM    PIC 99.
               10  DEDP-DD    PIC 99.
           05  DEDP-APPROVED-FLAG         PIC X.
           05  DEDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-SURVEYOR-REF          PIC X(12).
           05  DEDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-FILLER          PIC X(23).
