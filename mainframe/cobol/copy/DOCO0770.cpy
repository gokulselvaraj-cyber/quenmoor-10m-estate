      * ==================================================================
      * COPYBOOK : DOCO0770 - NORDIC1OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO0770.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(12).
           05  DOCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCO-SURVEYOR-REF          PIC X(12).
           05  DOCO-PRIORITY              PIC S9(9) COMP.
           05  DOCO-QUANTITY              PIC S9(9) COMP.
           05  DOCO-STATUS-CODE           PIC X(3).
           05  DOCO-EFFECTIVE-DATE        PIC 9(8).
           05  DOCO-EFFECTIVE-DATE-R REDEFINES DOCO-EFFECTIVE-DATE.
               10  DOCO-YYYY  PIC 9(4).
               10  DOCO-MM    PIC 99.
               10  DOCO-DD    PIC 99.
           05  DOCO-CURRENCY-CODE         PIC X(3).
           05  DOCO-CANCELLED-FLAG        PIC X.
           05  DOCO-FILLER          PIC X(28).
