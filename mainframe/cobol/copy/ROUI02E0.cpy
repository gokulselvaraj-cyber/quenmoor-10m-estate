      * ==================================================================
      * COPYBOOK : ROUI02E0 - NORDIC INLAND ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUI02E0.
           05  ROUI-REC-TYPE        PIC X(2).
           05  ROUI-ROUTE-NO              PIC X(12).
           05  ROUI-INLAND-REF            PIC X(10).
           05  ROUI-EFFECTIVE-DATE        PIC 9(8).
           05  ROUI-EFFECTIVE-DATE-R REDEFINES ROUI-EFFECTIVE-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-COUNTRY-CODE          PIC X(2).
           05  ROUI-EXPIRY-DATE           PIC 9(8).
           05  ROUI-EXPIRY-DATE-R REDEFINES ROUI-EXPIRY-DATE.
               10  ROUI-YYYY  PIC 9(4).
               10  ROUI-MM    PIC 99.
               10  ROUI-DD    PIC 99.
           05  ROUI-CREATED-BY            PIC X(12).
           05  ROUI-CONTACT-EMAIL         PIC X(80).
           05  ROUI-CURRENCY-CODE         PIC X(3).
           05  ROUI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUI-PRIORITY              PIC S9(9) COMP.
           05  ROUI-FILLER          PIC X(16).
