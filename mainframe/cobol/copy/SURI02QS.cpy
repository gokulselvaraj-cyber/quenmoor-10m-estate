      * ==================================================================
      * COPYBOOK : SURI02QS - NORDIC INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI02QS.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(16).
           05  SURI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURI-PERIL-CODE            PIC X(4).
           05  SURI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURI-COUNTRY-CODE          PIC X(2).
           05  SURI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURI-EXPIRY-DATE           PIC 9(8).
           05  SURI-EXPIRY-DATE-R REDEFINES SURI-EXPIRY-DATE.
               10  SURI-YYYY  PIC 9(4).
               10  SURI-MM    PIC 99.
               10  SURI-DD    PIC 99.
           05  SURI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURI-FILLER          PIC X(20).
