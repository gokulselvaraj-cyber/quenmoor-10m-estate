      * ==================================================================
      * COPYBOOK : CLAT002I - TRANSIT CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT002I.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAUSE-NO             PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(16).
           05  CLAT-SURVEYOR-REF          PIC X(12).
           05  CLAT-COUNTRY-CODE          PIC X(2).
           05  CLAT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAT-APPROVED-FLAG         PIC X.
           05  CLAT-PRIORITY              PIC S9(9) COMP.
           05  CLAT-EXPIRY-DATE           PIC 9(8).
           05  CLAT-EXPIRY-DATE-R REDEFINES CLAT-EXPIRY-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-PORT-OF-LOADING       PIC X(5).
           05  CLAT-FILLER          PIC X(34).
