      * ==================================================================
      * COPYBOOK : ROUH01QO - AMER HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH01QO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(16).
           05  ROUH-LINE-COUNT            PIC S9(9) COMP.
           05  ROUH-PERIL-CODE            PIC X(4).
           05  ROUH-EXPIRY-DATE           PIC 9(8).
           05  ROUH-EXPIRY-DATE-R REDEFINES ROUH-EXPIRY-DATE.
               10  ROUH-YYYY  PIC 9(4).
               10  ROUH-MM    PIC 99.
               10  ROUH-DD    PIC 99.
           05  ROUH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUH-BROKER-REF            PIC X(14).
           05  ROUH-CREATED-BY            PIC X(12).
           05  ROUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUH-SURVEYOR-REF          PIC X(12).
           05  ROUH-FILLER          PIC X(16).
