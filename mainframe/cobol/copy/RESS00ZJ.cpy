      * ==================================================================
      * COPYBOOK : RESS00ZJ - EMEA STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS00ZJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(10).
           05  RESS-COUNTRY-CODE          PIC X(2).
           05  RESS-VOYAGE-REF            PIC X(16).
           05  RESS-UPDATED-TS            PIC X(26).
           05  RESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESS-TREATY-REF            PIC X(12).
           05  RESS-EFFECTIVE-DATE        PIC 9(8).
           05  RESS-EFFECTIVE-DATE-R REDEFINES RESS-EFFECTIVE-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-CONTACT-EMAIL         PIC X(80).
           05  RESS-QUANTITY              PIC S9(9) COMP.
           05  RESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESS-FILLER          PIC X(23).
