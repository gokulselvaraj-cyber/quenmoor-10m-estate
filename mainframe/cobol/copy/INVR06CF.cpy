      * ==================================================================
      * COPYBOOK : INVR06CF - AMER1REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR06CF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(16).
           05  INVR-EFFECTIVE-DATE        PIC 9(8).
           05  INVR-EFFECTIVE-DATE-R REDEFINES INVR-EFFECTIVE-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-LINE-COUNT            PIC S9(9) COMP.
           05  INVR-EXPIRY-DATE           PIC 9(8).
           05  INVR-EXPIRY-DATE-R REDEFINES INVR-EXPIRY-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-PORT-OF-LOADING       PIC X(5).
           05  INVR-PORT-OF-DISCHARGE     PIC X(5).
           05  INVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVR-CARGO-CLASS           PIC X(4).
           05  INVR-FILLER          PIC X(31).
