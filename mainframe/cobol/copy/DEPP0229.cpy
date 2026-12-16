      * ==================================================================
      * COPYBOOK : DEPP0229 - AMER PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP0229.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(10).
           05  DEPP-VOYAGE-REF            PIC X(16).
           05  DEPP-PORT-OF-LOADING       PIC X(5).
           05  DEPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPP-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPP-CURRENCY-CODE         PIC X(3).
           05  DEPP-EFFECTIVE-DATE        PIC 9(8).
           05  DEPP-EFFECTIVE-DATE-R REDEFINES DEPP-EFFECTIVE-DATE.
               10  DEPP-YYYY  PIC 9(4).
               10  DEPP-MM    PIC 99.
               10  DEPP-DD    PIC 99.
           05  DEPP-UPDATED-TS            PIC X(26).
           05  DEPP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPP-COUNTRY-CODE          PIC X(2).
           05  DEPP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPP-FILLER          PIC X(25).
