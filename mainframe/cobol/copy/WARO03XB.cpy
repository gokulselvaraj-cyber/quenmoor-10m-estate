      * ==================================================================
      * COPYBOOK : WARO03XB - BALTIC OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO03XB.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(16).
           05  WARO-VESSEL-NAME           PIC X(40).
           05  WARO-CREATED-BY            PIC X(12).
           05  WARO-EFFECTIVE-DATE        PIC 9(8).
           05  WARO-EFFECTIVE-DATE-R REDEFINES WARO-EFFECTIVE-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-CURRENCY-CODE         PIC X(3).
           05  WARO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARO-SURVEYOR-REF          PIC X(12).
           05  WARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARO-FILLER          PIC X(39).
