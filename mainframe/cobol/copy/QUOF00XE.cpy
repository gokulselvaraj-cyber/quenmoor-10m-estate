      * ==================================================================
      * COPYBOOK : QUOF00XE - EMEA FLEET QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOF00XE.
           05  QUOF-REC-TYPE        PIC X(2).
           05  QUOF-QUOTE-NO              PIC X(12).
           05  QUOF-FLEET-REF             PIC X(16).
           05  QUOF-PERIL-CODE            PIC X(4).
           05  QUOF-SURVEYOR-REF          PIC X(12).
           05  QUOF-COUNTRY-CODE          PIC X(2).
           05  QUOF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOF-APPROVED-FLAG         PIC X.
           05  QUOF-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOF-SETTLEMENT-DATE       PIC 9(8).
           05  QUOF-SETTLEMENT-DATE-R REDEFINES QUOF-SETTLEMENT-DATE.
               10  QUOF-YYYY  PIC 9(4).
               10  QUOF-MM    PIC 99.
               10  QUOF-DD    PIC 99.
           05  QUOF-CONTACT-EMAIL         PIC X(80).
           05  QUOF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  QUOF-LINE-COUNT            PIC S9(9) COMP.
           05  QUOF-PRIORITY              PIC S9(9) COMP.
           05  QUOF-FILLER          PIC X(18).
