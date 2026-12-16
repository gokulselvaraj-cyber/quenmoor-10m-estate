      * ==================================================================
      * COPYBOOK : INSL02XF - IBERIA LIABILITY INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL02XF.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSURED-NO            PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(16).
           05  INSL-QUANTITY              PIC S9(9) COMP.
           05  INSL-STATUS-CODE           PIC X(3).
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-EXPIRY-DATE           PIC 9(8).
           05  INSL-EXPIRY-DATE-R REDEFINES INSL-EXPIRY-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-CONTACT-EMAIL         PIC X(80).
           05  INSL-EFFECTIVE-DATE        PIC 9(8).
           05  INSL-EFFECTIVE-DATE-R REDEFINES INSL-EFFECTIVE-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSL-FILLER          PIC X(19).
