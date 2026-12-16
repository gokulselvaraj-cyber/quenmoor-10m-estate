      * ==================================================================
      * COPYBOOK : PERT02SV - IBERIA TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT02SV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(16).
           05  PERT-PORT-OF-DISCHARGE     PIC X(5).
           05  PERT-PORT-OF-LOADING       PIC X(5).
           05  PERT-INSURED-NAME          PIC X(60).
           05  PERT-EFFECTIVE-DATE        PIC 9(8).
           05  PERT-EFFECTIVE-DATE-R REDEFINES PERT-EFFECTIVE-DATE.
               10  PERT-YYYY  PIC 9(4).
               10  PERT-MM    PIC 99.
               10  PERT-DD    PIC 99.
           05  PERT-VOYAGE-REF            PIC X(16).
           05  PERT-VESSEL-NAME           PIC X(40).
           05  PERT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERT-REMARKS               PIC X(120).
           05  PERT-FILLER          PIC X(23).
