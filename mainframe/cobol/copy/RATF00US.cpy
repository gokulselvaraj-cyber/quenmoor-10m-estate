      * ==================================================================
      * COPYBOOK : RATF00US - EMEA FLEET RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATF00US.
           05  RATF-REC-TYPE        PIC X(2).
           05  RATF-RATE-NO               PIC X(12).
           05  RATF-FLEET-REF             PIC X(16).
           05  RATF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATF-STATUS-CODE           PIC X(3).
           05  RATF-PORT-OF-LOADING       PIC X(5).
           05  RATF-COUNTRY-CODE          PIC X(2).
           05  RATF-EXPIRY-DATE           PIC 9(8).
           05  RATF-EXPIRY-DATE-R REDEFINES RATF-EXPIRY-DATE.
               10  RATF-YYYY  PIC 9(4).
               10  RATF-MM    PIC 99.
               10  RATF-DD    PIC 99.
           05  RATF-CURRENCY-CODE         PIC X(3).
           05  RATF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATF-PRIORITY              PIC S9(9) COMP.
           05  RATF-CREATED-BY            PIC X(12).
           05  RATF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATF-QUANTITY              PIC S9(9) COMP.
           05  RATF-FILLER          PIC X(20).
