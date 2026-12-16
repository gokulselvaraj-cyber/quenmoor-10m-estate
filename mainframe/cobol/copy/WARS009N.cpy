      * ==================================================================
      * COPYBOOK : WARS009N - STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS009N.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(10).
           05  WARS-EFFECTIVE-DATE        PIC 9(8).
           05  WARS-EFFECTIVE-DATE-R REDEFINES WARS-EFFECTIVE-DATE.
               10  WARS-YYYY  PIC 9(4).
               10  WARS-MM    PIC 99.
               10  WARS-DD    PIC 99.
           05  WARS-SURVEYOR-REF          PIC X(12).
           05  WARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARS-CREATED-TS            PIC X(26).
           05  WARS-LIEN-FLAG             PIC X.
           05  WARS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARS-CREATED-BY            PIC X(12).
           05  WARS-PORT-OF-DISCHARGE     PIC X(5).
           05  WARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARS-VOYAGE-REF            PIC X(16).
           05  WARS-PERIL-CODE            PIC X(4).
           05  WARS-FILLER          PIC X(27).
