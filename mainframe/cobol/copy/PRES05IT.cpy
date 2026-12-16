      * ==================================================================
      * COPYBOOK : PRES05IT - EMEA1STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES05IT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(12).
           05  PRES-SURVEYOR-REF          PIC X(12).
           05  PRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRES-LINE-COUNT            PIC S9(9) COMP.
           05  PRES-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PRES-CONTACT-EMAIL         PIC X(80).
           05  PRES-EXPIRY-DATE           PIC 9(8).
           05  PRES-EXPIRY-DATE-R REDEFINES PRES-EXPIRY-DATE.
               10  PRES-YYYY  PIC 9(4).
               10  PRES-MM    PIC 99.
               10  PRES-DD    PIC 99.
           05  PRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-QUANTITY              PIC S9(9) COMP.
           05  PRES-CURRENCY-CODE         PIC X(3).
           05  PRES-VESSEL-NAME           PIC X(40).
           05  PRES-REMARKS               PIC X(120).
           05  PRES-VOYAGE-REF            PIC X(16).
           05  PRES-FILLER          PIC X(21).
