      * ==================================================================
      * COPYBOOK : PORO04VE - LEVANT OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO04VE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(10).
           05  PORO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-APPROVED-FLAG         PIC X.
           05  PORO-SETTLEMENT-DATE       PIC 9(8).
           05  PORO-SETTLEMENT-DATE-R REDEFINES PORO-SETTLEMENT-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORO-VESSEL-NAME           PIC X(40).
           05  PORO-PERIL-CODE            PIC X(4).
           05  PORO-SURVEYOR-REF          PIC X(12).
           05  PORO-FILLER          PIC X(18).
