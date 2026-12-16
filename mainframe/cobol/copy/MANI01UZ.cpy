      * ==================================================================
      * COPYBOOK : MANI01UZ - AMER INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI01UZ.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(10).
           05  MANI-CREATED-TS            PIC X(26).
           05  MANI-TREATY-REF            PIC X(12).
           05  MANI-COUNTRY-CODE          PIC X(2).
           05  MANI-PRIORITY              PIC S9(9) COMP.
           05  MANI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANI-SETTLEMENT-DATE       PIC 9(8).
           05  MANI-SETTLEMENT-DATE-R REDEFINES MANI-SETTLEMENT-DATE.
               10  MANI-YYYY  PIC 9(4).
               10  MANI-MM    PIC 99.
               10  MANI-DD    PIC 99.
           05  MANI-APPROVED-FLAG         PIC X.
           05  MANI-UPDATED-TS            PIC X(26).
           05  MANI-VOYAGE-REF            PIC X(16).
           05  MANI-EFFECTIVE-DATE        PIC 9(8).
           05  MANI-EFFECTIVE-DATE-R REDEFINES MANI-EFFECTIVE-DATE.
               10  MANI-YYYY  PIC 9(4).
               10  MANI-MM    PIC 99.
               10  MANI-DD    PIC 99.
           05  MANI-FILLER          PIC X(27).
