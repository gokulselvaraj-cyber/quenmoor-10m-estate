      * ==================================================================
      * COPYBOOK : SLIL07V5 - GULF1LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL07V5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(16).
           05  SLIL-PERIL-CODE            PIC X(4).
           05  SLIL-PORT-OF-LOADING       PIC X(5).
           05  SLIL-APPROVED-FLAG         PIC X.
           05  SLIL-CONTACT-EMAIL         PIC X(80).
           05  SLIL-INSURED-NAME          PIC X(60).
           05  SLIL-CARGO-CLASS           PIC X(4).
           05  SLIL-VESSEL-NAME           PIC X(40).
           05  SLIL-LINE-COUNT            PIC S9(9) COMP.
           05  SLIL-EXPIRY-DATE           PIC 9(8).
           05  SLIL-EXPIRY-DATE-R REDEFINES SLIL-EXPIRY-DATE.
               10  SLIL-YYYY  PIC 9(4).
               10  SLIL-MM    PIC 99.
               10  SLIL-DD    PIC 99.
           05  SLIL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIL-FILLER          PIC X(33).
