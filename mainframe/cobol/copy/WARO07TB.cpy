      * ==================================================================
      * COPYBOOK : WARO07TB - GULF1OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO07TB.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(16).
           05  WARO-UPDATED-TS            PIC X(26).
           05  WARO-CONTACT-EMAIL         PIC X(80).
           05  WARO-EXPIRY-DATE           PIC 9(8).
           05  WARO-EXPIRY-DATE-R REDEFINES WARO-EXPIRY-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-CREATED-TS            PIC X(26).
           05  WARO-SETTLEMENT-DATE       PIC 9(8).
           05  WARO-SETTLEMENT-DATE-R REDEFINES WARO-SETTLEMENT-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-EFFECTIVE-DATE        PIC 9(8).
           05  WARO-EFFECTIVE-DATE-R REDEFINES WARO-EFFECTIVE-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARO-APPROVED-FLAG         PIC X.
           05  WARO-FILLER          PIC X(39).
