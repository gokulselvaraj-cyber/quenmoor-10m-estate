      * ==================================================================
      * COPYBOOK : INSH06TM - NORDIC1HULL INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSH06TM.
           05  INSH-REC-TYPE        PIC X(2).
           05  INSH-INSPECTION-NO         PIC X(12).
           05  INSH-HULL-REF              PIC X(12).
           05  INSH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSH-REMARKS               PIC X(120).
           05  INSH-TREATY-REF            PIC X(12).
           05  INSH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSH-PORT-OF-DISCHARGE     PIC X(5).
           05  INSH-UPDATED-TS            PIC X(26).
           05  INSH-CURRENCY-CODE         PIC X(3).
           05  INSH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSH-EFFECTIVE-DATE        PIC 9(8).
           05  INSH-EFFECTIVE-DATE-R REDEFINES INSH-EFFECTIVE-DATE.
               10  INSH-YYYY  PIC 9(4).
               10  INSH-MM    PIC 99.
               10  INSH-DD    PIC 99.
           05  INSH-FILLER          PIC X(26).
