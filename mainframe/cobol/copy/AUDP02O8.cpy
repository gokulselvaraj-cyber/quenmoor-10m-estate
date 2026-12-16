      * ==================================================================
      * COPYBOOK : AUDP02O8 - NORDIC PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP02O8.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(16).
           05  AUDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDP-VOYAGE-REF            PIC X(16).
           05  AUDP-SURVEYOR-REF          PIC X(12).
           05  AUDP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDP-SETTLEMENT-DATE       PIC 9(8).
           05  AUDP-SETTLEMENT-DATE-R REDEFINES AUDP-SETTLEMENT-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-CONTACT-EMAIL         PIC X(80).
           05  AUDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDP-FILLER          PIC X(24).
