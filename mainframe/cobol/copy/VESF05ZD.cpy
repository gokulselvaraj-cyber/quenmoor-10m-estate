      * ==================================================================
      * COPYBOOK : VESF05ZD - APAC1FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF05ZD.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(16).
           05  VESF-SURVEYOR-REF          PIC X(12).
           05  VESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESF-REMARKS               PIC X(120).
           05  VESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESF-EFFECTIVE-DATE        PIC 9(8).
           05  VESF-EFFECTIVE-DATE-R REDEFINES VESF-EFFECTIVE-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-PORT-OF-LOADING       PIC X(5).
           05  VESF-STATUS-CODE           PIC X(3).
           05  VESF-PRIORITY              PIC S9(9) COMP.
           05  VESF-FILLER          PIC X(17).
