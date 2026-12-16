      * ==================================================================
      * COPYBOOK : QUOH03UE - GULF HULL QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOH03UE.
           05  QUOH-REC-TYPE        PIC X(2).
           05  QUOH-QUOTE-NO              PIC X(12).
           05  QUOH-HULL-REF              PIC X(10).
           05  QUOH-COUNTRY-CODE          PIC X(2).
           05  QUOH-INSURED-NAME          PIC X(60).
           05  QUOH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOH-EXPIRY-DATE           PIC 9(8).
           05  QUOH-EXPIRY-DATE-R REDEFINES QUOH-EXPIRY-DATE.
               10  QUOH-YYYY  PIC 9(4).
               10  QUOH-MM    PIC 99.
               10  QUOH-DD    PIC 99.
           05  QUOH-QUANTITY              PIC S9(9) COMP.
           05  QUOH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOH-VESSEL-NAME           PIC X(40).
           05  QUOH-FILLER          PIC X(30).
