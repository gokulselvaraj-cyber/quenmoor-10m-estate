      * ==================================================================
      * COPYBOOK : QUOL01UQ - AMER LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL01UQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(16).
           05  QUOL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-COUNTRY-CODE          PIC X(2).
           05  QUOL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  QUOL-LIEN-FLAG             PIC X.
           05  QUOL-CANCELLED-FLAG        PIC X.
           05  QUOL-TREATY-REF            PIC X(12).
           05  QUOL-EXPIRY-DATE           PIC 9(8).
           05  QUOL-EXPIRY-DATE-R REDEFINES QUOL-EXPIRY-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-FILLER          PIC X(18).
