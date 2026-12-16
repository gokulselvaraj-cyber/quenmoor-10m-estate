      * ==================================================================
      * COPYBOOK : AUDL04XW - LEVANT LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL04XW.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(12).
           05  AUDL-CREATED-BY            PIC X(12).
           05  AUDL-SETTLEMENT-DATE       PIC 9(8).
           05  AUDL-SETTLEMENT-DATE-R REDEFINES AUDL-SETTLEMENT-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDL-COUNTRY-CODE          PIC X(2).
           05  AUDL-CONTACT-EMAIL         PIC X(80).
           05  AUDL-QUANTITY              PIC S9(9) COMP.
           05  AUDL-PRIORITY              PIC S9(9) COMP.
           05  AUDL-FILLER          PIC X(36).
