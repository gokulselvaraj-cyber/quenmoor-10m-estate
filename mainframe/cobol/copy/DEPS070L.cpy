      * ==================================================================
      * COPYBOOK : DEPS070L - NORDIC1STORAGE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPS070L.
           05  DEPS-REC-TYPE        PIC X(2).
           05  DEPS-DEPOT-NO              PIC X(12).
           05  DEPS-STORAGE-REF           PIC X(16).
           05  DEPS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPS-CURRENCY-CODE         PIC X(3).
           05  DEPS-COUNTRY-CODE          PIC X(2).
           05  DEPS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPS-REMARKS               PIC X(120).
           05  DEPS-QUANTITY              PIC S9(9) COMP.
           05  DEPS-FILLER          PIC X(37).
