      * ==================================================================
      * COPYBOOK : CLAT06QI - NORDIC1TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT06QI.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-COUNTRY-CODE          PIC X(2).
           05  CLAT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAT-LINE-COUNT            PIC S9(9) COMP.
           05  CLAT-CREATED-BY            PIC X(12).
           05  CLAT-VESSEL-NAME           PIC X(40).
           05  CLAT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-SURVEYOR-REF          PIC X(12).
           05  CLAT-QUANTITY              PIC S9(9) COMP.
           05  CLAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAT-EFFECTIVE-DATE        PIC 9(8).
           05  CLAT-EFFECTIVE-DATE-R REDEFINES CLAT-EFFECTIVE-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CLAT-PRIORITY              PIC S9(9) COMP.
           05  CLAT-FILLER          PIC X(34).
