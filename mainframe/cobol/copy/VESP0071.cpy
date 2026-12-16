      * ==================================================================
      * COPYBOOK : VESP0071 - PROJECT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESP0071.
           05  VESP-REC-TYPE        PIC X(2).
           05  VESP-VESSEL-NO             PIC X(12).
           05  VESP-PROJECT-REF           PIC X(12).
           05  VESP-SURVEYOR-REF          PIC X(12).
           05  VESP-PRIORITY              PIC S9(9) COMP.
           05  VESP-PORT-OF-LOADING       PIC X(5).
           05  VESP-QUANTITY              PIC S9(9) COMP.
           05  VESP-COUNTRY-CODE          PIC X(2).
           05  VESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESP-LINE-COUNT            PIC S9(9) COMP.
           05  VESP-BROKER-REF            PIC X(14).
           05  VESP-SETTLEMENT-DATE       PIC 9(8).
           05  VESP-SETTLEMENT-DATE-R REDEFINES VESP-SETTLEMENT-DATE.
               10  VESP-YYYY  PIC 9(4).
               10  VESP-MM    PIC 99.
               10  VESP-DD    PIC 99.
           05  VESP-CREATED-BY            PIC X(12).
           05  VESP-PORT-OF-DISCHARGE     PIC X(5).
           05  VESP-FILLER          PIC X(29).
