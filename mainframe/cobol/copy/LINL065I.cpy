      * ==================================================================
      * COPYBOOK : LINL065I - AMER1LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL065I.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-COUNTRY-CODE          PIC X(2).
           05  LINL-CANCELLED-FLAG        PIC X.
           05  LINL-EFFECTIVE-DATE        PIC 9(8).
           05  LINL-EFFECTIVE-DATE-R REDEFINES LINL-EFFECTIVE-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-SURVEYOR-REF          PIC X(12).
           05  LINL-STATUS-CODE           PIC X(3).
           05  LINL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-PRIORITY              PIC S9(9) COMP.
           05  LINL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINL-BROKER-REF            PIC X(14).
           05  LINL-FILLER          PIC X(22).
