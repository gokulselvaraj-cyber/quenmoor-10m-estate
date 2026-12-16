      * ==================================================================
      * COPYBOOK : CARP023W - AMER PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP023W.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(10).
           05  CARP-STATUS-CODE           PIC X(3).
           05  CARP-TREATY-REF            PIC X(12).
           05  CARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARP-EFFECTIVE-DATE        PIC 9(8).
           05  CARP-EFFECTIVE-DATE-R REDEFINES CARP-EFFECTIVE-DATE.
               10  CARP-YYYY  PIC 9(4).
               10  CARP-MM    PIC 99.
               10  CARP-DD    PIC 99.
           05  CARP-SURVEYOR-REF          PIC X(12).
           05  CARP-REMARKS               PIC X(120).
           05  CARP-APPROVED-FLAG         PIC X.
           05  CARP-COUNTRY-CODE          PIC X(2).
           05  CARP-FILLER          PIC X(36).
