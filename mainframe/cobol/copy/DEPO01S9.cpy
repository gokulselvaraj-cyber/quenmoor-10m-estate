      * ==================================================================
      * COPYBOOK : DEPO01S9 - AMER OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO01S9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(16).
           05  DEPO-PORT-OF-LOADING       PIC X(5).
           05  DEPO-CURRENCY-CODE         PIC X(3).
           05  DEPO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPO-VESSEL-NAME           PIC X(40).
           05  DEPO-EFFECTIVE-DATE        PIC 9(8).
           05  DEPO-EFFECTIVE-DATE-R REDEFINES DEPO-EFFECTIVE-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-SURVEYOR-REF          PIC X(12).
           05  DEPO-TREATY-REF            PIC X(12).
           05  DEPO-LIEN-FLAG             PIC X.
           05  DEPO-FILLER          PIC X(25).
