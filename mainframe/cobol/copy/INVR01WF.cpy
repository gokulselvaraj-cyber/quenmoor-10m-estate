      * ==================================================================
      * COPYBOOK : INVR01WF - AMER REINSURANCE INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVR01WF.
           05  INVR-REC-TYPE        PIC X(2).
           05  INVR-INVOICE-NO            PIC X(12).
           05  INVR-REINSURANCE-REF       PIC X(12).
           05  INVR-UPDATED-TS            PIC X(26).
           05  INVR-EXPIRY-DATE           PIC 9(8).
           05  INVR-EXPIRY-DATE-R REDEFINES INVR-EXPIRY-DATE.
               10  INVR-YYYY  PIC 9(4).
               10  INVR-MM    PIC 99.
               10  INVR-DD    PIC 99.
           05  INVR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVR-CARGO-CLASS           PIC X(4).
           05  INVR-COUNTRY-CODE          PIC X(2).
           05  INVR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVR-PORT-OF-LOADING       PIC X(5).
           05  INVR-SURVEYOR-REF          PIC X(12).
           05  INVR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INVR-CONTACT-EMAIL         PIC X(80).
           05  INVR-CURRENCY-CODE         PIC X(3).
           05  INVR-FILLER          PIC X(31).
