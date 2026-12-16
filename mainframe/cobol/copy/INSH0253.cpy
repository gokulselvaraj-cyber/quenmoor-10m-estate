      * ==================================================================
      * COPYBOOK : INSH0253 - AMER HULL INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH0253.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSURED-NO            PIC X(12).
           05  INSH-HULL-REF              PIC X(10).
           05  INSH-STATUS-CODE           PIC X(3).
           05  INSH-PERIL-CODE            PIC X(4).
           05  INSH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSH-SETTLEMENT-DATE       PIC 9(8).
           05  INSH-SETTLEMENT-DATE-R REDEFINES INSH-SETTLEMENT-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-EFFECTIVE-DATE        PIC 9(8).
           05  INSH-EFFECTIVE-DATE-R REDEFINES INSH-EFFECTIVE-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-VOYAGE-REF            PIC X(16).
           05  INSH-INSURED-NAME          PIC X(60).
           05  INSH-CONTACT-EMAIL         PIC X(80).
           05  INSH-FILLER          PIC X(31).
