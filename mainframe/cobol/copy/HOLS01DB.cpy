      * ==================================================================
      * COPYBOOK : HOLS01DB - APAC STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS01DB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(12).
           05  HOLS-PERIL-CODE            PIC X(4).
           05  HOLS-APPROVED-FLAG         PIC X.
           05  HOLS-EFFECTIVE-DATE        PIC 9(8).
           05  HOLS-EFFECTIVE-DATE-R REDEFINES HOLS-EFFECTIVE-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLS-CANCELLED-FLAG        PIC X.
           05  HOLS-TREATY-REF            PIC X(12).
           05  HOLS-SURVEYOR-REF          PIC X(12).
           05  HOLS-CREATED-TS            PIC X(26).
           05  HOLS-FILLER          PIC X(39).
