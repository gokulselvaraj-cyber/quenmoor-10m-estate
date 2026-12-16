      * ==================================================================
      * COPYBOOK : INCL059D - EMEA1LIABILITY INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCL059D.
           05  INCL-REC-TYPE        PIC X(2).
           05  INCL-INCIDENT-NO           PIC X(12).
           05  INCL-LIABILITY-REF         PIC X(10).
           05  INCL-STATUS-CODE           PIC X(3).
           05  INCL-VESSEL-NAME           PIC X(40).
           05  INCL-PORT-OF-DISCHARGE     PIC X(5).
           05  INCL-CURRENCY-CODE         PIC X(3).
           05  INCL-EXPIRY-DATE           PIC 9(8).
           05  INCL-EXPIRY-DATE-R REDEFINES INCL-EXPIRY-DATE.
               10  INCL-YYYY  PIC 9(4).
               10  INCL-MM    PIC 99.
               10  INCL-DD    PIC 99.
           05  INCL-APPROVED-FLAG         PIC X.
           05  INCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCL-FILLER          PIC X(17).
