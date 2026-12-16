      * ==================================================================
      * COPYBOOK : EXCI001F - INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI001F.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-COUNTRY-CODE          PIC X(2).
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-BROKER-REF            PIC X(14).
           05  EXCI-EXPIRY-DATE           PIC 9(8).
           05  EXCI-EXPIRY-DATE-R REDEFINES EXCI-EXPIRY-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCI-EFFECTIVE-DATE        PIC 9(8).
           05  EXCI-EFFECTIVE-DATE-R REDEFINES EXCI-EFFECTIVE-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-CONTACT-EMAIL         PIC X(80).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCI-CURRENCY-CODE         PIC X(3).
           05  EXCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-FILLER          PIC X(19).
