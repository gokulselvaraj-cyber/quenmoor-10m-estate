      * ==================================================================
      * COPYBOOK : TREP0238 - AMER PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP0238.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(16).
           05  TREP-COUNTRY-CODE          PIC X(2).
           05  TREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREP-VESSEL-NAME           PIC X(40).
           05  TREP-QUANTITY              PIC S9(9) COMP.
           05  TREP-PORT-OF-DISCHARGE     PIC X(5).
           05  TREP-EFFECTIVE-DATE        PIC 9(8).
           05  TREP-EFFECTIVE-DATE-R REDEFINES TREP-EFFECTIVE-DATE.
               10  TREP-YYYY  PIC 9(4).
               10  TREP-MM    PIC 99.
               10  TREP-DD    PIC 99.
           05  TREP-APPROVED-FLAG         PIC X.
           05  TREP-FILLER          PIC X(36).
