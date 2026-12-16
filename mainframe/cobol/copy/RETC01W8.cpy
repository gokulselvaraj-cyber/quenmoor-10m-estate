      * ==================================================================
      * COPYBOOK : RETC01W8 - AMER CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC01W8.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(12).
           05  RETC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETC-EXPIRY-DATE           PIC 9(8).
           05  RETC-EXPIRY-DATE-R REDEFINES RETC-EXPIRY-DATE.
               10  RETC-YYYY  PIC 9(4).
               10  RETC-MM    PIC 99.
               10  RETC-DD    PIC 99.
           05  RETC-CONTACT-EMAIL         PIC X(80).
           05  RETC-CREATED-BY            PIC X(12).
           05  RETC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETC-LIEN-FLAG             PIC X.
           05  RETC-FILLER          PIC X(24).
