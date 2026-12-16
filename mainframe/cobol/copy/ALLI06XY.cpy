      * ==================================================================
      * COPYBOOK : ALLI06XY - NORDIC1INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI06XY.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(16).
           05  ALLI-COUNTRY-CODE          PIC X(2).
           05  ALLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLI-EXPIRY-DATE           PIC 9(8).
           05  ALLI-EXPIRY-DATE-R REDEFINES ALLI-EXPIRY-DATE.
               10  ALLI-YYYY  PIC 9(4).
               10  ALLI-MM    PIC 99.
               10  ALLI-DD    PIC 99.
           05  ALLI-APPROVED-FLAG         PIC X.
           05  ALLI-CURRENCY-CODE         PIC X(3).
           05  ALLI-VESSEL-NAME           PIC X(40).
           05  ALLI-PRIORITY              PIC S9(9) COMP.
           05  ALLI-FILLER          PIC X(38).
