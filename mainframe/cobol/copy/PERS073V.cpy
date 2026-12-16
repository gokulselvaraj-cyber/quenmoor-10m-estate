      * ==================================================================
      * COPYBOOK : PERS073V - NORDIC1STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS073V.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(12).
           05  PERS-LINE-COUNT            PIC S9(9) COMP.
           05  PERS-EFFECTIVE-DATE        PIC 9(8).
           05  PERS-EFFECTIVE-DATE-R REDEFINES PERS-EFFECTIVE-DATE.
               10  PERS-YYYY  PIC 9(4).
               10  PERS-MM    PIC 99.
               10  PERS-DD    PIC 99.
           05  PERS-CARGO-CLASS           PIC X(4).
           05  PERS-PORT-OF-DISCHARGE     PIC X(5).
           05  PERS-QUANTITY              PIC S9(9) COMP.
           05  PERS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERS-CANCELLED-FLAG        PIC X.
           05  PERS-VESSEL-NAME           PIC X(40).
           05  PERS-FILLER          PIC X(35).
