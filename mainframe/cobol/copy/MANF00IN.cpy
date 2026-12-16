      * ==================================================================
      * COPYBOOK : MANF00IN - FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF00IN.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(10).
           05  MANF-SETTLEMENT-DATE       PIC 9(8).
           05  MANF-SETTLEMENT-DATE-R REDEFINES MANF-SETTLEMENT-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-REMARKS               PIC X(120).
           05  MANF-CONTACT-EMAIL         PIC X(80).
           05  MANF-VOYAGE-REF            PIC X(16).
           05  MANF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANF-EXPIRY-DATE           PIC 9(8).
           05  MANF-EXPIRY-DATE-R REDEFINES MANF-EXPIRY-DATE.
               10  MANF-YYYY  PIC 9(4).
               10  MANF-MM    PIC 99.
               10  MANF-DD    PIC 99.
           05  MANF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANF-FILLER          PIC X(39).
