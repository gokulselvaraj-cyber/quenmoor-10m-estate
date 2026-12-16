      * ==================================================================
      * COPYBOOK : CONS05S0 - APAC1STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS05S0.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-STATUS-CODE           PIC X(3).
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-QUANTITY              PIC S9(9) COMP.
           05  CONS-CURRENCY-CODE         PIC X(3).
           05  CONS-COUNTRY-CODE          PIC X(2).
           05  CONS-LINE-COUNT            PIC S9(9) COMP.
           05  CONS-EXPIRY-DATE           PIC 9(8).
           05  CONS-EXPIRY-DATE-R REDEFINES CONS-EXPIRY-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-FILLER          PIC X(16).
