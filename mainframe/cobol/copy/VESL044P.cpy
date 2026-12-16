      * ==================================================================
      * COPYBOOK : VESL044P - BALTIC LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL044P.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(16).
           05  VESL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESL-BROKER-REF            PIC X(14).
           05  VESL-SURVEYOR-REF          PIC X(12).
           05  VESL-EFFECTIVE-DATE        PIC 9(8).
           05  VESL-EFFECTIVE-DATE-R REDEFINES VESL-EFFECTIVE-DATE.
               10  VESL-YYYY  PIC 9(4).
               10  VESL-MM    PIC 99.
               10  VESL-DD    PIC 99.
           05  VESL-REMARKS               PIC X(120).
           05  VESL-PRIORITY              PIC S9(9) COMP.
           05  VESL-COUNTRY-CODE          PIC X(2).
           05  VESL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESL-PERIL-CODE            PIC X(4).
           05  VESL-TREATY-REF            PIC X(12).
           05  VESL-FILLER          PIC X(17).
