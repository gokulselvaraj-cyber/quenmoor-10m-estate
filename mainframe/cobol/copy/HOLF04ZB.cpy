      * ==================================================================
      * COPYBOOK : HOLF04ZB - LEVANT FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF04ZB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(10).
           05  HOLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLF-CANCELLED-FLAG        PIC X.
           05  HOLF-COUNTRY-CODE          PIC X(2).
           05  HOLF-INSURED-NAME          PIC X(60).
           05  HOLF-CONTACT-EMAIL         PIC X(80).
           05  HOLF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLF-EFFECTIVE-DATE        PIC 9(8).
           05  HOLF-EFFECTIVE-DATE-R REDEFINES HOLF-EFFECTIVE-DATE.
               10  HOLF-YYYY  PIC 9(4).
               10  HOLF-MM    PIC 99.
               10  HOLF-DD    PIC 99.
           05  HOLF-VOYAGE-REF            PIC X(16).
           05  HOLF-PRIORITY              PIC S9(9) COMP.
           05  HOLF-VESSEL-NAME           PIC X(40).
           05  HOLF-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLF-FILLER          PIC X(39).
