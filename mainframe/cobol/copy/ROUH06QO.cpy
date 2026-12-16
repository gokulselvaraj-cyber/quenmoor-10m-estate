      * ==================================================================
      * COPYBOOK : ROUH06QO - NORDIC1HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH06QO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(10).
           05  ROUH-QUANTITY              PIC S9(9) COMP.
           05  ROUH-VOYAGE-REF            PIC X(16).
           05  ROUH-LINE-COUNT            PIC S9(9) COMP.
           05  ROUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUH-CURRENCY-CODE         PIC X(3).
           05  ROUH-VESSEL-NAME           PIC X(40).
           05  ROUH-EFFECTIVE-DATE        PIC 9(8).
           05  ROUH-EFFECTIVE-DATE-R REDEFINES ROUH-EFFECTIVE-DATE.
               10  ROUH-YYYY  PIC 9(4).
               10  ROUH-MM    PIC 99.
               10  ROUH-DD    PIC 99.
           05  ROUH-COUNTRY-CODE          PIC X(2).
           05  ROUH-CANCELLED-FLAG        PIC X.
           05  ROUH-PRIORITY              PIC S9(9) COMP.
           05  ROUH-FILLER          PIC X(16).
