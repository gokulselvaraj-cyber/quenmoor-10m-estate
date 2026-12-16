      * ==================================================================
      * COPYBOOK : INSL004G - LIABILITY INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL004G.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSTALMENT-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-CARGO-CLASS           PIC X(4).
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-REMARKS               PIC X(120).
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-VOYAGE-REF            PIC X(16).
           05  INSL-EFFECTIVE-DATE        PIC 9(8).
           05  INSL-EFFECTIVE-DATE-R REDEFINES INSL-EFFECTIVE-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-SURVEYOR-REF          PIC X(12).
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSL-PORT-OF-DISCHARGE     PIC X(5).
           05  INSL-FILLER          PIC X(32).
