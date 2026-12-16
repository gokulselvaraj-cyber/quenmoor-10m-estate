      * ==================================================================
      * COPYBOOK : HOLS06XB - NORDIC1STORAGE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLS06XB.
           05  HOLS-REC-TYPE        PIC X(2).
           05  HOLS-HOLD-NO               PIC X(12).
           05  HOLS-STORAGE-REF           PIC X(16).
           05  HOLS-REMARKS               PIC X(120).
           05  HOLS-LIEN-FLAG             PIC X.
           05  HOLS-VOYAGE-REF            PIC X(16).
           05  HOLS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLS-CONTACT-EMAIL         PIC X(80).
           05  HOLS-APPROVED-FLAG         PIC X.
           05  HOLS-EFFECTIVE-DATE        PIC 9(8).
           05  HOLS-EFFECTIVE-DATE-R REDEFINES HOLS-EFFECTIVE-DATE.
               10  HOLS-YYYY  PIC 9(4).
               10  HOLS-MM    PIC 99.
               10  HOLS-DD    PIC 99.
           05  HOLS-CANCELLED-FLAG        PIC X.
           05  HOLS-PRIORITY              PIC S9(9) COMP.
           05  HOLS-FILLER          PIC X(39).
