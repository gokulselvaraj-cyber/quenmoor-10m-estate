      * ==================================================================
      * COPYBOOK : POLP05SC - APAC1PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP05SC.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(12).
           05  POLP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  POLP-EXPIRY-DATE           PIC 9(8).
           05  POLP-EXPIRY-DATE-R REDEFINES POLP-EXPIRY-DATE.
               10  POLP-YYYY  PIC 9(4).
               10  POLP-MM    PIC 99.
               10  POLP-DD    PIC 99.
           05  POLP-COUNTRY-CODE          PIC X(2).
           05  POLP-REMARKS               PIC X(120).
           05  POLP-PRIORITY              PIC S9(9) COMP.
           05  POLP-CURRENCY-CODE         PIC X(3).
           05  POLP-CREATED-BY            PIC X(12).
           05  POLP-CONTACT-EMAIL         PIC X(80).
           05  POLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLP-STATUS-CODE           PIC X(3).
           05  POLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLP-FILLER          PIC X(28).
