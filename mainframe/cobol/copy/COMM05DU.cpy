      * ==================================================================
      * COPYBOOK : COMM05DU - EMEA1MARINE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMM05DU.
           05  COMM-REC-TYPE        PIC X(2).
           05  COMM-COMMISSION-NO         PIC X(12).
           05  COMM-MARINE-REF            PIC X(16).
           05  COMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMM-PRIORITY              PIC S9(9) COMP.
           05  COMM-LINE-COUNT            PIC S9(9) COMP.
           05  COMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMM-CONTACT-EMAIL         PIC X(80).
           05  COMM-CURRENCY-CODE         PIC X(3).
           05  COMM-EXPIRY-DATE           PIC 9(8).
           05  COMM-EXPIRY-DATE-R REDEFINES COMM-EXPIRY-DATE.
               10  COMM-YYYY  PIC 9(4).
               10  COMM-MM    PIC 99.
               10  COMM-DD    PIC 99.
           05  COMM-EFFECTIVE-DATE        PIC 9(8).
           05  COMM-EFFECTIVE-DATE-R REDEFINES COMM-EFFECTIVE-DATE.
               10  COMM-YYYY  PIC 9(4).
               10  COMM-MM    PIC 99.
               10  COMM-DD    PIC 99.
           05  COMM-INSURED-NAME          PIC X(60).
           05  COMM-STATUS-CODE           PIC X(3).
           05  COMM-COUNTRY-CODE          PIC X(2).
           05  COMM-FILLER          PIC X(34).
