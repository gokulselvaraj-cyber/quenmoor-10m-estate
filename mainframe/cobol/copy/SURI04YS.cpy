      * ==================================================================
      * COPYBOOK : SURI04YS - LEVANT INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI04YS.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(10).
           05  SURI-APPROVED-FLAG         PIC X.
           05  SURI-CURRENCY-CODE         PIC X(3).
           05  SURI-CREATED-TS            PIC X(26).
           05  SURI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURI-COUNTRY-CODE          PIC X(2).
           05  SURI-EXPIRY-DATE           PIC 9(8).
           05  SURI-EXPIRY-DATE-R REDEFINES SURI-EXPIRY-DATE.
               10  SURI-YYYY  PIC 9(4).
               10  SURI-MM    PIC 99.
               10  SURI-DD    PIC 99.
           05  SURI-LINE-COUNT            PIC S9(9) COMP.
           05  SURI-VESSEL-NAME           PIC X(40).
           05  SURI-TREATY-REF            PIC X(12).
           05  SURI-FILLER          PIC X(20).
