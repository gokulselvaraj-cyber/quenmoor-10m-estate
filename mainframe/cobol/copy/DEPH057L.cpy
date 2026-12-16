      * ==================================================================
      * COPYBOOK : DEPH057L - EMEA1HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH057L.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(10).
           05  DEPH-SETTLEMENT-DATE       PIC 9(8).
           05  DEPH-SETTLEMENT-DATE-R REDEFINES DEPH-SETTLEMENT-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-INSURED-NAME          PIC X(60).
           05  DEPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPH-VESSEL-NAME           PIC X(40).
           05  DEPH-COUNTRY-CODE          PIC X(2).
           05  DEPH-CONTACT-EMAIL         PIC X(80).
           05  DEPH-LIEN-FLAG             PIC X.
           05  DEPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPH-PRIORITY              PIC S9(9) COMP.
           05  DEPH-EXPIRY-DATE           PIC 9(8).
           05  DEPH-EXPIRY-DATE-R REDEFINES DEPH-EXPIRY-DATE.
               10  DEPH-YYYY  PIC 9(4).
               10  DEPH-MM    PIC 99.
               10  DEPH-DD    PIC 99.
           05  DEPH-FILLER          PIC X(25).
