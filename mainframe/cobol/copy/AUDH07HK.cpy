      * ==================================================================
      * COPYBOOK : AUDH07HK - IBERIA1HULL AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDH07HK.
           05  AUDH-REC-TYPE        PIC X(2).
           05  AUDH-AUDIT-NO              PIC X(12).
           05  AUDH-HULL-REF              PIC X(16).
           05  AUDH-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-CURRENCY-CODE         PIC X(3).
           05  AUDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDH-EXPIRY-DATE           PIC 9(8).
           05  AUDH-EXPIRY-DATE-R REDEFINES AUDH-EXPIRY-DATE.
               10  AUDH-YYYY  PIC 9(4).
               10  AUDH-MM    PIC 99.
               10  AUDH-DD    PIC 99.
           05  AUDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDH-APPROVED-FLAG         PIC X.
           05  AUDH-UPDATED-TS            PIC X(26).
           05  AUDH-STATUS-CODE           PIC X(3).
           05  AUDH-FILLER          PIC X(24).
