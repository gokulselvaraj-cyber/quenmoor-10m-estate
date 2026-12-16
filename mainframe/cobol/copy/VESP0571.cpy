      * ==================================================================
      * COPYBOOK : VESP0571 - EMEA1PROJECT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESP0571.
           05  VESP-REC-TYPE        PIC X(2).
           05  VESP-VESSEL-NO             PIC X(12).
           05  VESP-PROJECT-REF           PIC X(12).
           05  VESP-PERIL-CODE            PIC X(4).
           05  VESP-LINE-COUNT            PIC S9(9) COMP.
           05  VESP-COUNTRY-CODE          PIC X(2).
           05  VESP-PORT-OF-LOADING       PIC X(5).
           05  VESP-INSURED-NAME          PIC X(60).
           05  VESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESP-VOYAGE-REF            PIC X(16).
           05  VESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESP-UPDATED-TS            PIC X(26).
           05  VESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESP-FILLER          PIC X(29).
