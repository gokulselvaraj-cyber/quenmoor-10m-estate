      * ==================================================================
      * COPYBOOK : INVO07LF - IBERIA1OFFSHORE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVO07LF.
           05  INVO-REC-TYPE        PIC X(2).
           05  INVO-INVOICE-NO            PIC X(12).
           05  INVO-OFFSHORE-REF          PIC X(16).
           05  INVO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVO-UPDATED-TS            PIC X(26).
           05  INVO-TREATY-REF            PIC X(12).
           05  INVO-VOYAGE-REF            PIC X(16).
           05  INVO-PORT-OF-LOADING       PIC X(5).
           05  INVO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVO-CANCELLED-FLAG        PIC X.
           05  INVO-LINE-COUNT            PIC S9(9) COMP.
           05  INVO-CONTACT-EMAIL         PIC X(80).
           05  INVO-LIEN-FLAG             PIC X.
           05  INVO-EXPIRY-DATE           PIC 9(8).
           05  INVO-EXPIRY-DATE-R REDEFINES INVO-EXPIRY-DATE.
               10  INVO-YYYY  PIC 9(4).
               10  INVO-MM    PIC 99.
               10  INVO-DD    PIC 99.
           05  INVO-FILLER          PIC X(19).
