      * ==================================================================
      * COPYBOOK : QUOL05QQ - APAC1LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL05QQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(16).
           05  QUOL-CONTACT-EMAIL         PIC X(80).
           05  QUOL-PORT-OF-LOADING       PIC X(5).
           05  QUOL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOL-CARGO-CLASS           PIC X(4).
           05  QUOL-SURVEYOR-REF          PIC X(12).
           05  QUOL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-CREATED-TS            PIC X(26).
           05  QUOL-EXPIRY-DATE           PIC 9(8).
           05  QUOL-EXPIRY-DATE-R REDEFINES QUOL-EXPIRY-DATE.
               10  QUOL-YYYY  PIC 9(4).
               10  QUOL-MM    PIC 99.
               10  QUOL-DD    PIC 99.
           05  QUOL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-VOYAGE-REF            PIC X(16).
           05  QUOL-FILLER          PIC X(18).
