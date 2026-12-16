      * ==================================================================
      * COPYBOOK : JOUM05KQ - APAC1MARINE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUM05KQ.
           05  JOUM-REC-TYPE        PIC X(2).
           05  JOUM-JOURNAL-NO            PIC X(12).
           05  JOUM-MARINE-REF            PIC X(12).
           05  JOUM-VESSEL-NAME           PIC X(40).
           05  JOUM-SURVEYOR-REF          PIC X(12).
           05  JOUM-TREATY-REF            PIC X(12).
           05  JOUM-CREATED-BY            PIC X(12).
           05  JOUM-CONTACT-EMAIL         PIC X(80).
           05  JOUM-EXPIRY-DATE           PIC 9(8).
           05  JOUM-EXPIRY-DATE-R REDEFINES JOUM-EXPIRY-DATE.
               10  JOUM-YYYY  PIC 9(4).
               10  JOUM-MM    PIC 99.
               10  JOUM-DD    PIC 99.
           05  JOUM-SETTLEMENT-DATE       PIC 9(8).
           05  JOUM-SETTLEMENT-DATE-R REDEFINES JOUM-SETTLEMENT-DATE.
               10  JOUM-YYYY  PIC 9(4).
               10  JOUM-MM    PIC 99.
               10  JOUM-DD    PIC 99.
           05  JOUM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUM-CURRENCY-CODE         PIC X(3).
           05  JOUM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUM-FILLER          PIC X(18).
