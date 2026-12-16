      * ==================================================================
      * COPYBOOK : AUDC04NW - LEVANT CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC04NW.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(12).
           05  AUDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDC-APPROVED-FLAG         PIC X.
           05  AUDC-VOYAGE-REF            PIC X(16).
           05  AUDC-CURRENCY-CODE         PIC X(3).
           05  AUDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDC-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDC-VESSEL-NAME           PIC X(40).
           05  AUDC-EXPIRY-DATE           PIC 9(8).
           05  AUDC-EXPIRY-DATE-R REDEFINES AUDC-EXPIRY-DATE.
               10  AUDC-YYYY  PIC 9(4).
               10  AUDC-MM    PIC 99.
               10  AUDC-DD    PIC 99.
           05  AUDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDC-CANCELLED-FLAG        PIC X.
           05  AUDC-CONTACT-EMAIL         PIC X(80).
           05  AUDC-FILLER          PIC X(36).
