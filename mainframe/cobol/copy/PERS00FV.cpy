      * ==================================================================
      * COPYBOOK : PERS00FV - STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS00FV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(12).
           05  PERS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERS-QUANTITY              PIC S9(9) COMP.
           05  PERS-LINE-COUNT            PIC S9(9) COMP.
           05  PERS-UPDATED-TS            PIC X(26).
           05  PERS-REMARKS               PIC X(120).
           05  PERS-TREATY-REF            PIC X(12).
           05  PERS-STATUS-CODE           PIC X(3).
           05  PERS-SETTLEMENT-DATE       PIC 9(8).
           05  PERS-SETTLEMENT-DATE-R REDEFINES PERS-SETTLEMENT-DATE.
               10  PERS-YYYY  PIC 9(4).
               10  PERS-MM    PIC 99.
               10  PERS-DD    PIC 99.
           05  PERS-FILLER          PIC X(35).
