      * ==================================================================
      * COPYBOOK : AUDM0838 - GULF1MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM0838.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(10).
           05  AUDM-SETTLEMENT-DATE       PIC 9(8).
           05  AUDM-SETTLEMENT-DATE-R REDEFINES AUDM-SETTLEMENT-DATE.
               10  AUDM-YYYY  PIC 9(4).
               10  AUDM-MM    PIC 99.
               10  AUDM-DD    PIC 99.
           05  AUDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDM-EXPIRY-DATE           PIC 9(8).
           05  AUDM-EXPIRY-DATE-R REDEFINES AUDM-EXPIRY-DATE.
               10  AUDM-YYYY  PIC 9(4).
               10  AUDM-MM    PIC 99.
               10  AUDM-DD    PIC 99.
           05  AUDM-LIEN-FLAG             PIC X.
           05  AUDM-CONTACT-EMAIL         PIC X(80).
           05  AUDM-CANCELLED-FLAG        PIC X.
           05  AUDM-SURVEYOR-REF          PIC X(12).
           05  AUDM-FILLER          PIC X(36).
