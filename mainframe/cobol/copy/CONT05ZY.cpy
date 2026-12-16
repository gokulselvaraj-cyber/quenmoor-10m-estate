      * ==================================================================
      * COPYBOOK : CONT05ZY - APAC1TRANSIT CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONT05ZY.
           05  CONT-REC-TYPE        PIC X(2).
           05  CONT-CONTAINER-NO          PIC X(12).
           05  CONT-TRANSIT-REF           PIC X(10).
           05  CONT-COUNTRY-CODE          PIC X(2).
           05  CONT-TREATY-REF            PIC X(12).
           05  CONT-VESSEL-NAME           PIC X(40).
           05  CONT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONT-STATUS-CODE           PIC X(3).
           05  CONT-EXPIRY-DATE           PIC 9(8).
           05  CONT-EXPIRY-DATE-R REDEFINES CONT-EXPIRY-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-REMARKS               PIC X(120).
           05  CONT-SURVEYOR-REF          PIC X(12).
           05  CONT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONT-EFFECTIVE-DATE        PIC 9(8).
           05  CONT-EFFECTIVE-DATE-R REDEFINES CONT-EFFECTIVE-DATE.
               10  CONT-YYYY  PIC 9(4).
               10  CONT-MM    PIC 99.
               10  CONT-DD    PIC 99.
           05  CONT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONT-FILLER          PIC X(38).
