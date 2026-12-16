      * ==================================================================
      * COPYBOOK : SURT02XG - IBERIA TRANSIT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURT02XG.
           05  SURT-REC-TYPE        PIC X(2).
           05  SURT-SURVEYOR-NO           PIC X(12).
           05  SURT-TRANSIT-REF           PIC X(12).
           05  SURT-UPDATED-TS            PIC X(26).
           05  SURT-COUNTRY-CODE          PIC X(2).
           05  SURT-STATUS-CODE           PIC X(3).
           05  SURT-SETTLEMENT-DATE       PIC 9(8).
           05  SURT-SETTLEMENT-DATE-R REDEFINES SURT-SETTLEMENT-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-LIEN-FLAG             PIC X.
           05  SURT-INSURED-NAME          PIC X(60).
           05  SURT-PORT-OF-LOADING       PIC X(5).
           05  SURT-EFFECTIVE-DATE        PIC 9(8).
           05  SURT-EFFECTIVE-DATE-R REDEFINES SURT-EFFECTIVE-DATE.
               10  SURT-YYYY  PIC 9(4).
               10  SURT-MM    PIC 99.
               10  SURT-DD    PIC 99.
           05  SURT-VESSEL-NAME           PIC X(40).
           05  SURT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURT-SURVEYOR-REF          PIC X(12).
           05  SURT-FILLER          PIC X(20).
