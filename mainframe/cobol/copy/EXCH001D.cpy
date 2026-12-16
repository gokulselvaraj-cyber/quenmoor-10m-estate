      * ==================================================================
      * COPYBOOK : EXCH001D - HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH001D.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-EFFECTIVE-DATE        PIC 9(8).
           05  EXCH-EFFECTIVE-DATE-R REDEFINES EXCH-EFFECTIVE-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-CREATED-BY            PIC X(12).
           05  EXCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCH-STATUS-CODE           PIC X(3).
           05  EXCH-TREATY-REF            PIC X(12).
           05  EXCH-VOYAGE-REF            PIC X(16).
           05  EXCH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-FILLER          PIC X(17).
