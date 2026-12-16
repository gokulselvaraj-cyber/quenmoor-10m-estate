      * ==================================================================
      * COPYBOOK : RENT00OH - EMEA TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT00OH.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(12).
           05  RENT-VOYAGE-REF            PIC X(16).
           05  RENT-TREATY-REF            PIC X(12).
           05  RENT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENT-UPDATED-TS            PIC X(26).
           05  RENT-EFFECTIVE-DATE        PIC 9(8).
           05  RENT-EFFECTIVE-DATE-R REDEFINES RENT-EFFECTIVE-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENT-CREATED-BY            PIC X(12).
           05  RENT-EXPIRY-DATE           PIC 9(8).
           05  RENT-EXPIRY-DATE-R REDEFINES RENT-EXPIRY-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-STATUS-CODE           PIC X(3).
           05  RENT-QUANTITY              PIC S9(9) COMP.
           05  RENT-FILLER          PIC X(33).
