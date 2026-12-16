      * ==================================================================
      * COPYBOOK : BORI00U9 - EMEA INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI00U9.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(10).
           05  BORI-STATUS-CODE           PIC X(3).
           05  BORI-CONTACT-EMAIL         PIC X(80).
           05  BORI-TREATY-REF            PIC X(12).
           05  BORI-REMARKS               PIC X(120).
           05  BORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORI-SETTLEMENT-DATE       PIC 9(8).
           05  BORI-SETTLEMENT-DATE-R REDEFINES BORI-SETTLEMENT-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-VESSEL-NAME           PIC X(40).
           05  BORI-CANCELLED-FLAG        PIC X.
           05  BORI-EFFECTIVE-DATE        PIC 9(8).
           05  BORI-EFFECTIVE-DATE-R REDEFINES BORI-EFFECTIVE-DATE.
               10  BORI-YYYY  PIC 9(4).
               10  BORI-MM    PIC 99.
               10  BORI-DD    PIC 99.
           05  BORI-PORT-OF-DISCHARGE     PIC X(5).
           05  BORI-FILLER          PIC X(25).
