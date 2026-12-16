      * ==================================================================
      * COPYBOOK : SALM01WX - AMER MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM01WX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(10).
           05  SALM-CREATED-TS            PIC X(26).
           05  SALM-CURRENCY-CODE         PIC X(3).
           05  SALM-CONTACT-EMAIL         PIC X(80).
           05  SALM-VOYAGE-REF            PIC X(16).
           05  SALM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALM-EXPIRY-DATE           PIC 9(8).
           05  SALM-EXPIRY-DATE-R REDEFINES SALM-EXPIRY-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-STATUS-CODE           PIC X(3).
           05  SALM-COUNTRY-CODE          PIC X(2).
           05  SALM-FILLER          PIC X(25).
