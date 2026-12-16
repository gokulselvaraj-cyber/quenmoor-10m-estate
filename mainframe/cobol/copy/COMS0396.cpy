      * ==================================================================
      * COPYBOOK : COMS0396 - IBERIA STORAGE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMS0396.
           05  COMS-REC-TYPE        PIC X(2).
           05  COMS-COMMISSION-NO         PIC X(12).
           05  COMS-STORAGE-REF           PIC X(12).
           05  COMS-CONTACT-EMAIL         PIC X(80).
           05  COMS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMS-PORT-OF-DISCHARGE     PIC X(5).
           05  COMS-STATUS-CODE           PIC X(3).
           05  COMS-LINE-COUNT            PIC S9(9) COMP.
           05  COMS-QUANTITY              PIC S9(9) COMP.
           05  COMS-CREATED-TS            PIC X(26).
           05  COMS-COUNTRY-CODE          PIC X(2).
           05  COMS-SETTLEMENT-DATE       PIC 9(8).
           05  COMS-SETTLEMENT-DATE-R REDEFINES COMS-SETTLEMENT-DATE.
               10  COMS-YYYY  PIC 9(4).
               10  COMS-MM    PIC 99.
               10  COMS-DD    PIC 99.
           05  COMS-SURVEYOR-REF          PIC X(12).
           05  COMS-FILLER          PIC X(34).
