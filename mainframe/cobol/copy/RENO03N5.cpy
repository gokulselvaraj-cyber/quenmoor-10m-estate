      * ==================================================================
      * COPYBOOK : RENO03N5 - GULF OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO03N5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(10).
           05  RENO-TREATY-REF            PIC X(12).
           05  RENO-QUANTITY              PIC S9(9) COMP.
           05  RENO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENO-EFFECTIVE-DATE        PIC 9(8).
           05  RENO-EFFECTIVE-DATE-R REDEFINES RENO-EFFECTIVE-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-COUNTRY-CODE          PIC X(2).
           05  RENO-SURVEYOR-REF          PIC X(12).
           05  RENO-PRIORITY              PIC S9(9) COMP.
           05  RENO-CANCELLED-FLAG        PIC X.
           05  RENO-FILLER          PIC X(33).
