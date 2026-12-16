      * ==================================================================
      * COPYBOOK : ACCM02FY - NORDIC MARINE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCM02FY.
           05  ACCM-REC-TYPE        PIC X(2).
           05  ACCM-ACCUMULATION-NO       PIC X(12).
           05  ACCM-MARINE-REF            PIC X(16).
           05  ACCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCM-REMARKS               PIC X(120).
           05  ACCM-VOYAGE-REF            PIC X(16).
           05  ACCM-LINE-COUNT            PIC S9(9) COMP.
           05  ACCM-INSURED-NAME          PIC X(60).
           05  ACCM-PRIORITY              PIC S9(9) COMP.
           05  ACCM-COUNTRY-CODE          PIC X(2).
           05  ACCM-STATUS-CODE           PIC X(3).
           05  ACCM-EFFECTIVE-DATE        PIC 9(8).
           05  ACCM-EFFECTIVE-DATE-R REDEFINES ACCM-EFFECTIVE-DATE.
               10  ACCM-YYYY  PIC 9(4).
               10  ACCM-MM    PIC 99.
               10  ACCM-DD    PIC 99.
           05  ACCM-PORT-OF-LOADING       PIC X(5).
           05  ACCM-TREATY-REF            PIC X(12).
           05  ACCM-FILLER          PIC X(38).
