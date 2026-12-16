      * ==================================================================
      * COPYBOOK : PRES02QT - NORDIC STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES02QT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(10).
           05  PRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-STATUS-CODE           PIC X(3).
           05  PRES-PORT-OF-LOADING       PIC X(5).
           05  PRES-CARGO-CLASS           PIC X(4).
           05  PRES-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRES-QUANTITY              PIC S9(9) COMP.
           05  PRES-PRIORITY              PIC S9(9) COMP.
           05  PRES-PERIL-CODE            PIC X(4).
           05  PRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-EFFECTIVE-DATE        PIC 9(8).
           05  PRES-EFFECTIVE-DATE-R REDEFINES PRES-EFFECTIVE-DATE.
               10  PRES-YYYY  PIC 9(4).
               10  PRES-MM    PIC 99.
               10  PRES-DD    PIC 99.
           05  PRES-FILLER          PIC X(21).
