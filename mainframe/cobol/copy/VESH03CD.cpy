      * ==================================================================
      * COPYBOOK : VESH03CD - GULF HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH03CD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(16).
           05  VESH-CURRENCY-CODE         PIC X(3).
           05  VESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESH-LIEN-FLAG             PIC X.
           05  VESH-EXPIRY-DATE           PIC 9(8).
           05  VESH-EXPIRY-DATE-R REDEFINES VESH-EXPIRY-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-CREATED-BY            PIC X(12).
           05  VESH-CONTACT-EMAIL         PIC X(80).
           05  VESH-INSURED-NAME          PIC X(60).
           05  VESH-VOYAGE-REF            PIC X(16).
           05  VESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESH-PERIL-CODE            PIC X(4).
           05  VESH-COUNTRY-CODE          PIC X(2).
           05  VESH-EFFECTIVE-DATE        PIC 9(8).
           05  VESH-EFFECTIVE-DATE-R REDEFINES VESH-EFFECTIVE-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-FILLER          PIC X(29).
