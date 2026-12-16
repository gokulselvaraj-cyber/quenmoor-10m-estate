      * ==================================================================
      * COPYBOOK : LINS0766 - NORDIC1STORAGE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINS0766.
           05  LINS-REC-TYPE        PIC X(2).
           05  LINS-LINESLIP-NO           PIC X(12).
           05  LINS-STORAGE-REF           PIC X(16).
           05  LINS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINS-COUNTRY-CODE          PIC X(2).
           05  LINS-EFFECTIVE-DATE        PIC 9(8).
           05  LINS-EFFECTIVE-DATE-R REDEFINES LINS-EFFECTIVE-DATE.
               10  LINS-YYYY  PIC 9(4).
               10  LINS-MM    PIC 99.
               10  LINS-DD    PIC 99.
           05  LINS-CURRENCY-CODE         PIC X(3).
           05  LINS-CREATED-BY            PIC X(12).
           05  LINS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINS-PRIORITY              PIC S9(9) COMP.
           05  LINS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINS-CREATED-TS            PIC X(26).
           05  LINS-FILLER          PIC X(22).
