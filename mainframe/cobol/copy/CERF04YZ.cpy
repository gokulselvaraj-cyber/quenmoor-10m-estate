      * ==================================================================
      * COPYBOOK : CERF04YZ - LEVANT FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF04YZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-VESSEL-NAME           PIC X(40).
           05  CERF-EFFECTIVE-DATE        PIC 9(8).
           05  CERF-EFFECTIVE-DATE-R REDEFINES CERF-EFFECTIVE-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERF-PERIL-CODE            PIC X(4).
           05  CERF-LINE-COUNT            PIC S9(9) COMP.
           05  CERF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERF-STATUS-CODE           PIC X(3).
           05  CERF-FILLER          PIC X(27).
