      * ==================================================================
      * COPYBOOK : DEPH03JL - GULF HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH03JL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(12).
           05  DEPH-LIEN-FLAG             PIC X.
           05  DEPH-EXPIRY-DATE           PIC 9(8).
           05  DEPH-EXPIRY-DATE-R REDEFINES DEPH-EXPIRY-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-STATUS-CODE           PIC X(3).
           05  DEPH-COUNTRY-CODE          PIC X(2).
           05  DEPH-CONTACT-EMAIL         PIC X(80).
           05  DEPH-EFFECTIVE-DATE        PIC 9(8).
           05  DEPH-EFFECTIVE-DATE-R REDEFINES DEPH-EFFECTIVE-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-CREATED-TS            PIC X(26).
           05  DEPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPH-INSURED-NAME          PIC X(60).
           05  DEPH-TREATY-REF            PIC X(12).
           05  DEPH-LINE-COUNT            PIC S9(9) COMP.
           05  DEPH-FILLER          PIC X(25).
