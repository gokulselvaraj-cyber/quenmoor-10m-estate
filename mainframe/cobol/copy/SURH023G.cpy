      * ==================================================================
      * COPYBOOK : SURH023G - AMER HULL SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURH023G.
           05  SURH-REC-TYPE        PIC X(2).
           05  SURH-SURVEYOR-NO           PIC X(12).
           05  SURH-HULL-REF              PIC X(12).
           05  SURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURH-SETTLEMENT-DATE       PIC 9(8).
           05  SURH-SETTLEMENT-DATE-R REDEFINES SURH-SETTLEMENT-DATE.
               10  SURH-YYYY  PIC 9(4).
               10  SURH-MM    PIC 99.
               10  SURH-DD    PIC 99.
           05  SURH-CARGO-CLASS           PIC X(4).
           05  SURH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURH-CREATED-BY            PIC X(12).
           05  SURH-CURRENCY-CODE         PIC X(3).
           05  SURH-PERIL-CODE            PIC X(4).
           05  SURH-FILLER          PIC X(20).
