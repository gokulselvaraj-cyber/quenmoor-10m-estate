      * ==================================================================
      * COPYBOOK : INSP00MS - EMEA PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP00MS.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-SETTLEMENT-DATE       PIC 9(8).
           05  INSP-SETTLEMENT-DATE-R REDEFINES INSP-SETTLEMENT-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-SURVEYOR-REF          PIC X(12).
           05  INSP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSP-CREATED-BY            PIC X(12).
           05  INSP-PERIL-CODE            PIC X(4).
           05  INSP-COUNTRY-CODE          PIC X(2).
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-FILLER          PIC X(20).
