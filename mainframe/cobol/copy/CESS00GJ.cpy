      * ==================================================================
      * COPYBOOK : CESS00GJ - STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS00GJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(12).
           05  CESS-APPROVED-FLAG         PIC X.
           05  CESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESS-CURRENCY-CODE         PIC X(3).
           05  CESS-STATUS-CODE           PIC X(3).
           05  CESS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-EFFECTIVE-DATE        PIC 9(8).
           05  CESS-EFFECTIVE-DATE-R REDEFINES CESS-EFFECTIVE-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESS-CREATED-TS            PIC X(26).
           05  CESS-FILLER          PIC X(35).
