      * ==================================================================
      * COPYBOOK : CERS02GZ - NORDIC STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS02GZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(10).
           05  CERS-CREATED-BY            PIC X(12).
           05  CERS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERS-PORT-OF-DISCHARGE     PIC X(5).
           05  CERS-STATUS-CODE           PIC X(3).
           05  CERS-QUANTITY              PIC S9(9) COMP.
           05  CERS-COUNTRY-CODE          PIC X(2).
           05  CERS-EFFECTIVE-DATE        PIC 9(8).
           05  CERS-EFFECTIVE-DATE-R REDEFINES CERS-EFFECTIVE-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-FILLER          PIC X(27).
