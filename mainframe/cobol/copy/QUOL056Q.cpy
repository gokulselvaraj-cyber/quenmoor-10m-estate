      * ==================================================================
      * COPYBOOK : QUOL056Q - EMEA1LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL056Q.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(16).
           05  QUOL-EFFECTIVE-DATE        PIC 9(8).
           05  QUOL-EFFECTIVE-DATE-R REDEFINES QUOL-EFFECTIVE-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-CARGO-CLASS           PIC X(4).
           05  QUOL-UPDATED-TS            PIC X(26).
           05  QUOL-EXPIRY-DATE           PIC 9(8).
           05  QUOL-EXPIRY-DATE-R REDEFINES QUOL-EXPIRY-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-PRIORITY              PIC S9(9) COMP.
           05  QUOL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOL-CURRENCY-CODE         PIC X(3).
           05  QUOL-CONTACT-EMAIL         PIC X(80).
           05  QUOL-APPROVED-FLAG         PIC X.
           05  QUOL-PORT-OF-LOADING       PIC X(5).
           05  QUOL-LIEN-FLAG             PIC X.
           05  QUOL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOL-FILLER          PIC X(18).
