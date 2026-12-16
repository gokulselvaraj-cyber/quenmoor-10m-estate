      * ==================================================================
      * COPYBOOK : SALS0349 - IBERIA STORAGE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALS0349.
           05  SALS-REC-TYPE        PIC X(2).
           05  SALS-SALVAGE-NO            PIC X(12).
           05  SALS-STORAGE-REF           PIC X(10).
           05  SALS-BROKER-REF            PIC X(14).
           05  SALS-LINE-COUNT            PIC S9(9) COMP.
           05  SALS-UPDATED-TS            PIC X(26).
           05  SALS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALS-CREATED-TS            PIC X(26).
           05  SALS-CANCELLED-FLAG        PIC X.
           05  SALS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALS-SURVEYOR-REF          PIC X(12).
           05  SALS-PORT-OF-LOADING       PIC X(5).
           05  SALS-STATUS-CODE           PIC X(3).
           05  SALS-INSURED-NAME          PIC X(60).
           05  SALS-EFFECTIVE-DATE        PIC 9(8).
           05  SALS-EFFECTIVE-DATE-R REDEFINES SALS-EFFECTIVE-DATE.
               10  SALS-YYYY  PIC 9(4).
               10  SALS-MM    PIC 99.
               10  SALS-DD    PIC 99.
           05  SALS-FILLER          PIC X(25).
