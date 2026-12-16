      * ==================================================================
      * COPYBOOK : MANI006Z - INLAND MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANI006Z.
           05  MANI-REC-TYPE        PIC X(2).
           05  MANI-MANIFEST-NO           PIC X(12).
           05  MANI-INLAND-REF            PIC X(16).
           05  MANI-STATUS-CODE           PIC X(3).
           05  MANI-PORT-OF-LOADING       PIC X(5).
           05  MANI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANI-CURRENCY-CODE         PIC X(3).
           05  MANI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANI-UPDATED-TS            PIC X(26).
           05  MANI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANI-EFFECTIVE-DATE        PIC 9(8).
           05  MANI-EFFECTIVE-DATE-R REDEFINES MANI-EFFECTIVE-DATE.
               10  MANI-YYYY  PIC 9(4).
               10  MANI-MM    PIC 99.
               10  MANI-DD    PIC 99.
           05  MANI-COUNTRY-CODE          PIC X(2).
           05  MANI-CARGO-CLASS           PIC X(4).
           05  MANI-VESSEL-NAME           PIC X(40).
           05  MANI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANI-FILLER          PIC X(27).
