      * ==================================================================
      * COPYBOOK : HOLP07IZ - IBERIA1PROJECT HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLP07IZ.
           05  HOLP-REC-TYPE        PIC X(2).
           05  HOLP-HOLD-NO               PIC X(12).
           05  HOLP-PROJECT-REF           PIC X(12).
           05  HOLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLP-CANCELLED-FLAG        PIC X.
           05  HOLP-COUNTRY-CODE          PIC X(2).
           05  HOLP-EFFECTIVE-DATE        PIC 9(8).
           05  HOLP-EFFECTIVE-DATE-R REDEFINES HOLP-EFFECTIVE-DATE.
               10  HOLP-YYYY  PIC 9(4).
               10  HOLP-MM    PIC 99.
               10  HOLP-DD    PIC 99.
           05  HOLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLP-TREATY-REF            PIC X(12).
           05  HOLP-STATUS-CODE           PIC X(3).
           05  HOLP-PERIL-CODE            PIC X(4).
           05  HOLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLP-FILLER          PIC X(27).
