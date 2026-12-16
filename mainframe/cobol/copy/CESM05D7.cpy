      * ==================================================================
      * COPYBOOK : CESM05D7 - EMEA1MARINE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESM05D7.
           05  CESM-REC-TYPE        PIC X(2).
           05  CESM-CESSION-NO            PIC X(12).
           05  CESM-MARINE-REF            PIC X(12).
           05  CESM-UPDATED-TS            PIC X(26).
           05  CESM-PRIORITY              PIC S9(9) COMP.
           05  CESM-TREATY-REF            PIC X(12).
           05  CESM-BROKER-REF            PIC X(14).
           05  CESM-PORT-OF-LOADING       PIC X(5).
           05  CESM-CANCELLED-FLAG        PIC X.
           05  CESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESM-LIEN-FLAG             PIC X.
           05  CESM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESM-EFFECTIVE-DATE        PIC 9(8).
           05  CESM-EFFECTIVE-DATE-R REDEFINES CESM-EFFECTIVE-DATE.
               10  CESM-YYYY  PIC 9(4).
               10  CESM-MM    PIC 99.
               10  CESM-DD    PIC 99.
           05  CESM-FILLER          PIC X(35).
