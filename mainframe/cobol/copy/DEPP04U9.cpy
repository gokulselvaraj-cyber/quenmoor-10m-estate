      * ==================================================================
      * COPYBOOK : DEPP04U9 - LEVANT PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP04U9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(10).
           05  DEPP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPP-VESSEL-NAME           PIC X(40).
           05  DEPP-CREATED-TS            PIC X(26).
           05  DEPP-TREATY-REF            PIC X(12).
           05  DEPP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPP-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPP-EFFECTIVE-DATE        PIC 9(8).
           05  DEPP-EFFECTIVE-DATE-R REDEFINES DEPP-EFFECTIVE-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-PORT-OF-LOADING       PIC X(5).
           05  DEPP-FILLER          PIC X(25).
