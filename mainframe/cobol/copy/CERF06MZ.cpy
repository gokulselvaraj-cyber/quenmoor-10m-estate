      * ==================================================================
      * COPYBOOK : CERF06MZ - AMER1FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF06MZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-UPDATED-TS            PIC X(26).
           05  CERF-TREATY-REF            PIC X(12).
           05  CERF-QUANTITY              PIC S9(9) COMP.
           05  CERF-SURVEYOR-REF          PIC X(12).
           05  CERF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERF-STATUS-CODE           PIC X(3).
           05  CERF-SETTLEMENT-DATE       PIC 9(8).
           05  CERF-SETTLEMENT-DATE-R REDEFINES CERF-SETTLEMENT-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-EFFECTIVE-DATE        PIC 9(8).
           05  CERF-EFFECTIVE-DATE-R REDEFINES CERF-EFFECTIVE-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-REMARKS               PIC X(120).
           05  CERF-FILLER          PIC X(27).
