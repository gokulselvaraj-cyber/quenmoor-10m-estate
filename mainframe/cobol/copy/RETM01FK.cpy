      * ==================================================================
      * COPYBOOK : RETM01FK - APAC MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM01FK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-CREATED-TS            PIC X(26).
           05  RETM-EFFECTIVE-DATE        PIC 9(8).
           05  RETM-EFFECTIVE-DATE-R REDEFINES RETM-EFFECTIVE-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-INSURED-NAME          PIC X(60).
           05  RETM-PORT-OF-LOADING       PIC X(5).
           05  RETM-CANCELLED-FLAG        PIC X.
           05  RETM-FILLER          PIC X(24).
