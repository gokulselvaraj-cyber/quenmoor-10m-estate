      * ==================================================================
      * COPYBOOK : INCH0291 - NORDIC HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH0291.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(12).
           05  INCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCH-QUANTITY              PIC S9(9) COMP.
           05  INCH-COUNTRY-CODE          PIC X(2).
           05  INCH-PRIORITY              PIC S9(9) COMP.
           05  INCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCH-EFFECTIVE-DATE        PIC 9(8).
           05  INCH-EFFECTIVE-DATE-R REDEFINES INCH-EFFECTIVE-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-PORT-OF-LOADING       PIC X(5).
           05  INCH-REMARKS               PIC X(120).
           05  INCH-CONTACT-EMAIL         PIC X(80).
           05  INCH-CARGO-CLASS           PIC X(4).
           05  INCH-STATUS-CODE           PIC X(3).
           05  INCH-FILLER          PIC X(29).
