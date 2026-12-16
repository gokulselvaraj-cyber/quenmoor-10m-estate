      * ==================================================================
      * COPYBOOK : INSH0393 - IBERIA HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH0393.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-BROKER-REF            PIC X(14).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-COUNTRY-CODE          PIC X(2).
           05  INSH-LINE-COUNT            PIC S9(9) COMP.
           05  INSH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSH-CURRENCY-CODE         PIC X(3).
           05  INSH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSH-EXPIRY-DATE           PIC 9(8).
           05  INSH-EXPIRY-DATE-R REDEFINES INSH-EXPIRY-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-FILLER          PIC X(31).
