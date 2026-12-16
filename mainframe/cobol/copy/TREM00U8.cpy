      * ==================================================================
      * COPYBOOK : TREM00U8 - EMEA MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM00U8.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(10).
           05  TREM-TREATY-REF            PIC X(12).
           05  TREM-CREATED-TS            PIC X(26).
           05  TREM-BROKER-REF            PIC X(14).
           05  TREM-COUNTRY-CODE          PIC X(2).
           05  TREM-CURRENCY-CODE         PIC X(3).
           05  TREM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREM-APPROVED-FLAG         PIC X.
           05  TREM-EFFECTIVE-DATE        PIC 9(8).
           05  TREM-EFFECTIVE-DATE-R REDEFINES TREM-EFFECTIVE-DATE.
               10  TREM-YYYY  PIC 9(4).
               10  TREM-MM    PIC 99.
               10  TREM-DD    PIC 99.
           05  TREM-FILLER          PIC X(24).
