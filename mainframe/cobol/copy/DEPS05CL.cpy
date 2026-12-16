      * ==================================================================
      * COPYBOOK : DEPS05CL - EMEA1STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS05CL.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(10).
           05  DEPS-CREATED-TS            PIC X(26).
           05  DEPS-SETTLEMENT-DATE       PIC 9(8).
           05  DEPS-SETTLEMENT-DATE-R REDEFINES DEPS-SETTLEMENT-DATE.
               10  DEPS-YYYY  PIC 9(4).
               10  DEPS-MM    PIC 99.
               10  DEPS-DD    PIC 99.
           05  DEPS-TREATY-REF            PIC X(12).
           05  DEPS-PORT-OF-LOADING       PIC X(5).
           05  DEPS-STATUS-CODE           PIC X(3).
           05  DEPS-VESSEL-NAME           PIC X(40).
           05  DEPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPS-FILLER          PIC X(37).
