      * ==================================================================
      * COPYBOOK : WARS06XN - NORDIC1STORAGE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARS06XN.
           05  WARS-REC-TYPE        PIC X(2).
           05  WARS-WARRANTY-NO           PIC X(12).
           05  WARS-STORAGE-REF           PIC X(10).
           05  WARS-COUNTRY-CODE          PIC X(2).
           05  WARS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARS-CREATED-BY            PIC X(12).
           05  WARS-QUANTITY              PIC S9(9) COMP.
           05  WARS-PERIL-CODE            PIC X(4).
           05  WARS-VESSEL-NAME           PIC X(40).
           05  WARS-SETTLEMENT-DATE       PIC 9(8).
           05  WARS-SETTLEMENT-DATE-R REDEFINES WARS-SETTLEMENT-DATE.
               10  WARS-YYYY  PIC 9(4).
               10  WARS-MM    PIC 99.
               10  WARS-DD    PIC 99.
           05  WARS-LIEN-FLAG             PIC X.
           05  WARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARS-PRIORITY              PIC S9(9) COMP.
           05  WARS-FILLER          PIC X(27).
