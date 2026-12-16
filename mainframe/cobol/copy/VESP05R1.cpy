      * ==================================================================
      * COPYBOOK : VESP05R1 - APAC1PROJECT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESP05R1.
           05  VESP-REC-TYPE        PIC X(2).
           05  VESP-VESSEL-NO             PIC X(12).
           05  VESP-PROJECT-REF           PIC X(10).
           05  VESP-QUANTITY              PIC S9(9) COMP.
           05  VESP-SURVEYOR-REF          PIC X(12).
           05  VESP-COUNTRY-CODE          PIC X(2).
           05  VESP-STATUS-CODE           PIC X(3).
           05  VESP-EFFECTIVE-DATE        PIC 9(8).
           05  VESP-EFFECTIVE-DATE-R REDEFINES VESP-EFFECTIVE-DATE.
               10  VESP-YYYY  PIC 9(4).
               10  VESP-MM    PIC 99.
               10  VESP-DD    PIC 99.
           05  VESP-REMARKS               PIC X(120).
           05  VESP-CARGO-CLASS           PIC X(4).
           05  VESP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESP-PORT-OF-DISCHARGE     PIC X(5).
           05  VESP-LIEN-FLAG             PIC X.
           05  VESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESP-CREATED-TS            PIC X(26).
           05  VESP-FILLER          PIC X(29).
