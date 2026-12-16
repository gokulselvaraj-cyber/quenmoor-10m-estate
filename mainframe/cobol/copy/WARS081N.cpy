      * ==================================================================
      * COPYBOOK : WARS081N - GULF1STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS081N.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(10).
           05  WARS-QUANTITY              PIC S9(9) COMP.
           05  WARS-EFFECTIVE-DATE        PIC 9(8).
           05  WARS-EFFECTIVE-DATE-R REDEFINES WARS-EFFECTIVE-DATE.
               10  WARS-YYYY  PIC 9(4).
               10  WARS-MM    PIC 99.
               10  WARS-DD    PIC 99.
           05  WARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-CONTACT-EMAIL         PIC X(80).
           05  WARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARS-COUNTRY-CODE          PIC X(2).
           05  WARS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARS-FILLER          PIC X(27).
