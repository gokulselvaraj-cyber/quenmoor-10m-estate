      * ==================================================================
      * COPYBOOK : WARO00LB - EMEA OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO00LB.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(10).
           05  WARO-EXPIRY-DATE           PIC 9(8).
           05  WARO-EXPIRY-DATE-R REDEFINES WARO-EXPIRY-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-INSURED-NAME          PIC X(60).
           05  WARO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARO-CREATED-BY            PIC X(12).
           05  WARO-EFFECTIVE-DATE        PIC 9(8).
           05  WARO-EFFECTIVE-DATE-R REDEFINES WARO-EFFECTIVE-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-APPROVED-FLAG         PIC X.
           05  WARO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARO-VESSEL-NAME           PIC X(40).
           05  WARO-FILLER          PIC X(39).
