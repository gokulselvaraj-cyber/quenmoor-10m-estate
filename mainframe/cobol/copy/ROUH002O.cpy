      * ==================================================================
      * COPYBOOK : ROUH002O - HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH002O.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(12).
           05  ROUH-CURRENCY-CODE         PIC X(3).
           05  ROUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUH-PRIORITY              PIC S9(9) COMP.
           05  ROUH-EFFECTIVE-DATE        PIC 9(8).
           05  ROUH-EFFECTIVE-DATE-R REDEFINES ROUH-EFFECTIVE-DATE.
               10  ROUH-YYYY  PIC 9(4).
               10  ROUH-MM    PIC 99.
               10  ROUH-DD    PIC 99.
           05  ROUH-SETTLEMENT-DATE       PIC 9(8).
           05  ROUH-SETTLEMENT-DATE-R REDEFINES ROUH-SETTLEMENT-DATE.
               10  ROUH-YYYY  PIC 9(4).
               10  ROUH-MM    PIC 99.
               10  ROUH-DD    PIC 99.
           05  ROUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUH-PORT-OF-LOADING       PIC X(5).
           05  ROUH-FILLER          PIC X(16).
