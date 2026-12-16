      * ==================================================================
      * COPYBOOK : CONI01XA - AMER INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI01XA.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(16).
           05  CONI-TREATY-REF            PIC X(12).
           05  CONI-PRIORITY              PIC S9(9) COMP.
           05  CONI-REMARKS               PIC X(120).
           05  CONI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-COUNTRY-CODE          PIC X(2).
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-VOYAGE-REF            PIC X(16).
           05  CONI-EFFECTIVE-DATE        PIC 9(8).
           05  CONI-EFFECTIVE-DATE-R REDEFINES CONI-EFFECTIVE-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-FILLER          PIC X(38).
