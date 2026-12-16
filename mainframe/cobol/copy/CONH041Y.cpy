      * ==================================================================
      * COPYBOOK : CONH041Y - BALTIC HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH041Y.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(16).
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-LINE-COUNT            PIC S9(9) COMP.
           05  CONH-EFFECTIVE-DATE        PIC 9(8).
           05  CONH-EFFECTIVE-DATE-R REDEFINES CONH-EFFECTIVE-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-TREATY-REF            PIC X(12).
           05  CONH-CURRENCY-CODE         PIC X(3).
           05  CONH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-CREATED-BY            PIC X(12).
           05  CONH-FILLER          PIC X(38).
