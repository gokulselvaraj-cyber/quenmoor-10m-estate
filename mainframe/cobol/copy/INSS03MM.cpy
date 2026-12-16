      * ==================================================================
      * COPYBOOK : INSS03MM - GULF STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS03MM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-COUNTRY-CODE          PIC X(2).
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-FILLER          PIC X(38).
