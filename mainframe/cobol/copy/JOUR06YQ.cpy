      * ==================================================================
      * COPYBOOK : JOUR06YQ - NORDIC1REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR06YQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(12).
           05  JOUR-PRIORITY              PIC S9(9) COMP.
           05  JOUR-STATUS-CODE           PIC X(3).
           05  JOUR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUR-PORT-OF-LOADING       PIC X(5).
           05  JOUR-COUNTRY-CODE          PIC X(2).
           05  JOUR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUR-TREATY-REF            PIC X(12).
           05  JOUR-CARGO-CLASS           PIC X(4).
           05  JOUR-EFFECTIVE-DATE        PIC 9(8).
           05  JOUR-EFFECTIVE-DATE-R REDEFINES JOUR-EFFECTIVE-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-FILLER          PIC X(18).
