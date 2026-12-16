      * ==================================================================
      * COPYBOOK : JOUB03OE - GULF BROKER JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUB03OE.
           05  JOUB-REC-TYPE        PIC X(2).
           05  JOUB-JOURNAL-NO            PIC X(12).
           05  JOUB-BROKER-REF            PIC X(12).
           05  JOUB-CONTACT-EMAIL         PIC X(80).
           05  JOUB-CARGO-CLASS           PIC X(4).
           05  JOUB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUB-UPDATED-TS            PIC X(26).
           05  JOUB-LINE-COUNT            PIC S9(9) COMP.
           05  JOUB-APPROVED-FLAG         PIC X.
           05  JOUB-COUNTRY-CODE          PIC X(2).
           05  JOUB-VESSEL-NAME           PIC X(40).
           05  JOUB-TREATY-REF            PIC X(12).
           05  JOUB-SETTLEMENT-DATE       PIC 9(8).
           05  JOUB-SETTLEMENT-DATE-R REDEFINES JOUB-SETTLEMENT-DATE.
               10  JOUB-YYYY  PIC 9(4).
               10  JOUB-MM    PIC 99.
               10  JOUB-DD    PIC 99.
           05  JOUB-FILLER          PIC X(30).
