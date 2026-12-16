      * ==================================================================
      * COPYBOOK : SURO07K4 - IBERIA1OFFSHORE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURO07K4.
           05  SURO-REC-TYPE        PIC X(2).
           05  SURO-SURVEYOR-NO           PIC X(12).
           05  SURO-OFFSHORE-REF          PIC X(16).
           05  SURO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURO-EXPIRY-DATE           PIC 9(8).
           05  SURO-EXPIRY-DATE-R REDEFINES SURO-EXPIRY-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-SURVEYOR-REF          PIC X(12).
           05  SURO-STATUS-CODE           PIC X(3).
           05  SURO-LINE-COUNT            PIC S9(9) COMP.
           05  SURO-EFFECTIVE-DATE        PIC 9(8).
           05  SURO-EFFECTIVE-DATE-R REDEFINES SURO-EFFECTIVE-DATE.
               10  SURO-YYYY  PIC 9(4).
               10  SURO-MM    PIC 99.
               10  SURO-DD    PIC 99.
           05  SURO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURO-INSURED-NAME          PIC X(60).
           05  SURO-PORT-OF-DISCHARGE     PIC X(5).
           05  SURO-FILLER          PIC X(20).
