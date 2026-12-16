      * ==================================================================
      * COPYBOOK : AUDL00HW - LIABILITY AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDL00HW.
           05  AUDL-REC-TYPE        PIC X(2).
           05  AUDL-AUDIT-NO              PIC X(12).
           05  AUDL-LIABILITY-REF         PIC X(16).
           05  AUDL-CARGO-CLASS           PIC X(4).
           05  AUDL-TREATY-REF            PIC X(12).
           05  AUDL-EXPIRY-DATE           PIC 9(8).
           05  AUDL-EXPIRY-DATE-R REDEFINES AUDL-EXPIRY-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-COUNTRY-CODE          PIC X(2).
           05  AUDL-SETTLEMENT-DATE       PIC 9(8).
           05  AUDL-SETTLEMENT-DATE-R REDEFINES AUDL-SETTLEMENT-DATE.
               10  AUDL-YYYY  PIC 9(4).
               10  AUDL-MM    PIC 99.
               10  AUDL-DD    PIC 99.
           05  AUDL-CONTACT-EMAIL         PIC X(80).
           05  AUDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDL-FILLER          PIC X(36).
