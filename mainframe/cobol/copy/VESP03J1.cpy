      * ==================================================================
      * COPYBOOK : VESP03J1 - GULF PROJECT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESP03J1.
           05  VESP-REC-TYPE        PIC X(2).
           05  VESP-VESSEL-NO             PIC X(12).
           05  VESP-PROJECT-REF           PIC X(16).
           05  VESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESP-CANCELLED-FLAG        PIC X.
           05  VESP-INSURED-NAME          PIC X(60).
           05  VESP-CREATED-TS            PIC X(26).
           05  VESP-SURVEYOR-REF          PIC X(12).
           05  VESP-STATUS-CODE           PIC X(3).
           05  VESP-REMARKS               PIC X(120).
           05  VESP-SETTLEMENT-DATE       PIC 9(8).
           05  VESP-SETTLEMENT-DATE-R REDEFINES VESP-SETTLEMENT-DATE.
               10  VESP-YYYY  PIC 9(4).
               10  VESP-MM    PIC 99.
               10  VESP-DD    PIC 99.
           05  VESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESP-PERIL-CODE            PIC X(4).
           05  VESP-FILLER          PIC X(29).
