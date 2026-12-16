      * ==================================================================
      * COPYBOOK : LINF06W6 - NORDIC1FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF06W6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(16).
           05  LINF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINF-LIEN-FLAG             PIC X.
           05  LINF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINF-QUANTITY              PIC S9(9) COMP.
           05  LINF-SURVEYOR-REF          PIC X(12).
           05  LINF-SETTLEMENT-DATE       PIC 9(8).
           05  LINF-SETTLEMENT-DATE-R REDEFINES LINF-SETTLEMENT-DATE.
               10  LINF-YYYY  PIC 9(4).
               10  LINF-MM    PIC 99.
               10  LINF-DD    PIC 99.
           05  LINF-STATUS-CODE           PIC X(3).
           05  LINF-COUNTRY-CODE          PIC X(2).
           05  LINF-FILLER          PIC X(22).
