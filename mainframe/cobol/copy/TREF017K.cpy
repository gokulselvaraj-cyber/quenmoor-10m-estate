      * ==================================================================
      * COPYBOOK : TREF017K - APAC FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF017K.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(16).
           05  TREF-SURVEYOR-REF          PIC X(12).
           05  TREF-VESSEL-NAME           PIC X(40).
           05  TREF-CARGO-CLASS           PIC X(4).
           05  TREF-BROKER-REF            PIC X(14).
           05  TREF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREF-QUANTITY              PIC S9(9) COMP.
           05  TREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-SETTLEMENT-DATE       PIC 9(8).
           05  TREF-SETTLEMENT-DATE-R REDEFINES TREF-SETTLEMENT-DATE.
               10  TREF-YYYY  PIC 9(4).
               10  TREF-MM    PIC 99.
               10  TREF-DD    PIC 99.
           05  TREF-APPROVED-FLAG         PIC X.
           05  TREF-FILLER          PIC X(24).
