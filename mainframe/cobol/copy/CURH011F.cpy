      * ==================================================================
      * COPYBOOK : CURH011F - EMEA HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH011F.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(12).
           05  CURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURH-VESSEL-NAME           PIC X(40).
           05  CURH-EXPIRY-DATE           PIC 9(8).
           05  CURH-EXPIRY-DATE-R REDEFINES CURH-EXPIRY-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-QUANTITY              PIC S9(9) COMP.
           05  CURH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURH-CONTACT-EMAIL         PIC X(80).
           05  CURH-EFFECTIVE-DATE        PIC 9(8).
           05  CURH-EFFECTIVE-DATE-R REDEFINES CURH-EFFECTIVE-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURH-FILLER          PIC X(19).
