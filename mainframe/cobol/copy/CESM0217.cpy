      * ==================================================================
      * COPYBOOK : CESM0217 - AMER MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM0217.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(12).
           05  CESM-VOYAGE-REF            PIC X(16).
           05  CESM-INSURED-NAME          PIC X(60).
           05  CESM-QUANTITY              PIC S9(9) COMP.
           05  CESM-CURRENCY-CODE         PIC X(3).
           05  CESM-COUNTRY-CODE          PIC X(2).
           05  CESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESM-EFFECTIVE-DATE        PIC 9(8).
           05  CESM-EFFECTIVE-DATE-R REDEFINES CESM-EFFECTIVE-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-TREATY-REF            PIC X(12).
           05  CESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESM-PORT-OF-LOADING       PIC X(5).
           05  CESM-FILLER          PIC X(35).
