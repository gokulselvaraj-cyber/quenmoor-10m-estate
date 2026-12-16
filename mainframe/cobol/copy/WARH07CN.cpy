      * ==================================================================
      * COPYBOOK : WARH07CN - IBERIA1HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH07CN.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(12).
           05  WARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARH-PORT-OF-LOADING       PIC X(5).
           05  WARH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARH-EXPIRY-DATE           PIC 9(8).
           05  WARH-EXPIRY-DATE-R REDEFINES WARH-EXPIRY-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-REMARKS               PIC X(120).
           05  WARH-COUNTRY-CODE          PIC X(2).
           05  WARH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARH-EFFECTIVE-DATE        PIC 9(8).
           05  WARH-EFFECTIVE-DATE-R REDEFINES WARH-EFFECTIVE-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-FILLER          PIC X(39).
