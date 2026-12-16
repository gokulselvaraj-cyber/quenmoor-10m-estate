      * ==================================================================
      * COPYBOOK : RENF009H - FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF009H.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(16).
           05  RENF-CURRENCY-CODE         PIC X(3).
           05  RENF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENF-EFFECTIVE-DATE        PIC 9(8).
           05  RENF-EFFECTIVE-DATE-R REDEFINES RENF-EFFECTIVE-DATE.
               10  RENF-YYYY  PIC 9(4).
               10  RENF-MM    PIC 99.
               10  RENF-DD    PIC 99.
           05  RENF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENF-EXPIRY-DATE           PIC 9(8).
           05  RENF-EXPIRY-DATE-R REDEFINES RENF-EXPIRY-DATE.
               10  RENF-YYYY  PIC 9(4).
               10  RENF-MM    PIC 99.
               10  RENF-DD    PIC 99.
           05  RENF-QUANTITY              PIC S9(9) COMP.
           05  RENF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENF-INSURED-NAME          PIC X(60).
           05  RENF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENF-VOYAGE-REF            PIC X(16).
           05  RENF-PORT-OF-LOADING       PIC X(5).
           05  RENF-SETTLEMENT-DATE       PIC 9(8).
           05  RENF-SETTLEMENT-DATE-R REDEFINES RENF-SETTLEMENT-DATE.
               10  RENF-YYYY  PIC 9(4).
               10  RENF-MM    PIC 99.
               10  RENF-DD    PIC 99.
           05  RENF-FILLER          PIC X(21).
