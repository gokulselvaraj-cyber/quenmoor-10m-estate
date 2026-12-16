      * ==================================================================
      * COPYBOOK : CLAT01QI - AMER TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT01QI.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(12).
           05  CLAT-VESSEL-NAME           PIC X(40).
           05  CLAT-CREATED-BY            PIC X(12).
           05  CLAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-EFFECTIVE-DATE        PIC 9(8).
           05  CLAT-EFFECTIVE-DATE-R REDEFINES CLAT-EFFECTIVE-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-CONTACT-EMAIL         PIC X(80).
           05  CLAT-LINE-COUNT            PIC S9(9) COMP.
           05  CLAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAT-CREATED-TS            PIC X(26).
           05  CLAT-CURRENCY-CODE         PIC X(3).
           05  CLAT-VOYAGE-REF            PIC X(16).
           05  CLAT-FILLER          PIC X(34).
