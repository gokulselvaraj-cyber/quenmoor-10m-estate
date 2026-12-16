      * ==================================================================
      * COPYBOOK : TREL00GW - LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL00GW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(16).
           05  TREL-SURVEYOR-REF          PIC X(12).
           05  TREL-QUANTITY              PIC S9(9) COMP.
           05  TREL-CREATED-BY            PIC X(12).
           05  TREL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREL-PORT-OF-LOADING       PIC X(5).
           05  TREL-SETTLEMENT-DATE       PIC 9(8).
           05  TREL-SETTLEMENT-DATE-R REDEFINES TREL-SETTLEMENT-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREL-CONTACT-EMAIL         PIC X(80).
           05  TREL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREL-EFFECTIVE-DATE        PIC 9(8).
           05  TREL-EFFECTIVE-DATE-R REDEFINES TREL-EFFECTIVE-DATE.
               10  TREL-YYYY  PIC 9(4).
               10  TREL-MM    PIC 99.
               10  TREL-DD    PIC 99.
           05  TREL-FILLER          PIC X(24).
