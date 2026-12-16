      * ==================================================================
      * COPYBOOK : CLAO02H6 - NORDIC OFFSHORE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAO02H6.
           05  CLAO-REC-TYPE        PIC X(2).
           05  CLAO-CLAUSE-NO             PIC X(12).
           05  CLAO-OFFSHORE-REF          PIC X(12).
           05  CLAO-APPROVED-FLAG         PIC X.
           05  CLAO-PERIL-CODE            PIC X(4).
           05  CLAO-COUNTRY-CODE          PIC X(2).
           05  CLAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAO-VESSEL-NAME           PIC X(40).
           05  CLAO-VOYAGE-REF            PIC X(16).
           05  CLAO-CURRENCY-CODE         PIC X(3).
           05  CLAO-EFFECTIVE-DATE        PIC 9(8).
           05  CLAO-EFFECTIVE-DATE-R REDEFINES CLAO-EFFECTIVE-DATE.
               10  CLAO-YYYY  PIC 9(4).
               10  CLAO-MM    PIC 99.
               10  CLAO-DD    PIC 99.
           05  CLAO-FILLER          PIC X(34).
