      * ==================================================================
      * COPYBOOK : RETM04RK - LEVANT MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM04RK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(12).
           05  RETM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETM-SURVEYOR-REF          PIC X(12).
           05  RETM-EFFECTIVE-DATE        PIC 9(8).
           05  RETM-EFFECTIVE-DATE-R REDEFINES RETM-EFFECTIVE-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETM-PORT-OF-DISCHARGE     PIC X(5).
           05  RETM-APPROVED-FLAG         PIC X.
           05  RETM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RETM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETM-FILLER          PIC X(24).
