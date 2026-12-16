      * ==================================================================
      * COPYBOOK : EXCS01UD - AMER STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS01UD.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCS-COUNTRY-CODE          PIC X(2).
           05  EXCS-STATUS-CODE           PIC X(3).
           05  EXCS-EXPIRY-DATE           PIC 9(8).
           05  EXCS-EXPIRY-DATE-R REDEFINES EXCS-EXPIRY-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-FILLER          PIC X(29).
