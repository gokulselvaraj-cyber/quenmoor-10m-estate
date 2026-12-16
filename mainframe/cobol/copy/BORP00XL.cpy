      * ==================================================================
      * COPYBOOK : BORP00XL - EMEA PROJECT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORP00XL.
           05  BORP-REC-TYPE        PIC X(2).
           05  BORP-BORDEREAU-NO          PIC X(12).
           05  BORP-PROJECT-REF           PIC X(16).
           05  BORP-LINE-COUNT            PIC S9(9) COMP.
           05  BORP-EFFECTIVE-DATE        PIC 9(8).
           05  BORP-EFFECTIVE-DATE-R REDEFINES BORP-EFFECTIVE-DATE.
               10  BORP-YYYY  PIC 9(4).
               10  BORP-MM    PIC 99.
               10  BORP-DD    PIC 99.
           05  BORP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORP-PORT-OF-LOADING       PIC X(5).
           05  BORP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORP-CURRENCY-CODE         PIC X(3).
           05  BORP-APPROVED-FLAG         PIC X.
           05  BORP-FILLER          PIC X(25).
