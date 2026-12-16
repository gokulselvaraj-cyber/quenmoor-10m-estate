      * ==================================================================
      * COPYBOOK : LINH05D6 - EMEA1HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH05D6.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(16).
           05  LINH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINH-SURVEYOR-REF          PIC X(12).
           05  LINH-LIEN-FLAG             PIC X.
           05  LINH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINH-COUNTRY-CODE          PIC X(2).
           05  LINH-EXPIRY-DATE           PIC 9(8).
           05  LINH-EXPIRY-DATE-R REDEFINES LINH-EXPIRY-DATE.
               10  LINH-YYYY  PIC 9(4).
               10  LINH-MM    PIC 99.
               10  LINH-DD    PIC 99.
           05  LINH-CREATED-BY            PIC X(12).
           05  LINH-FILLER          PIC X(34).
