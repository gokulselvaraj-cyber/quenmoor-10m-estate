      * ==================================================================
      * COPYBOOK : ROUH052O - EMEA1HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH052O.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(16).
           05  ROUH-CANCELLED-FLAG        PIC X.
           05  ROUH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUH-UPDATED-TS            PIC X(26).
           05  ROUH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ROUH-PORT-OF-LOADING       PIC X(5).
           05  ROUH-QUANTITY              PIC S9(9) COMP.
           05  ROUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUH-APPROVED-FLAG         PIC X.
           05  ROUH-EXPIRY-DATE           PIC 9(8).
           05  ROUH-EXPIRY-DATE-R REDEFINES ROUH-EXPIRY-DATE.
               10  ROUH-YYYY  PIC 9(4).
               10  ROUH-MM    PIC 99.
               10  ROUH-DD    PIC 99.
           05  ROUH-REMARKS               PIC X(120).
           05  ROUH-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUH-FILLER          PIC X(16).
