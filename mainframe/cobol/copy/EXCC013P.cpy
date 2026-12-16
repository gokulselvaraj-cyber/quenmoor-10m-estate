      * ==================================================================
      * COPYBOOK : EXCC013P - EMEA CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC013P.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(16).
           05  EXCC-INSURED-NAME          PIC X(60).
           05  EXCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCC-LIEN-FLAG             PIC X.
           05  EXCC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-STATUS-CODE           PIC X(3).
           05  EXCC-EFFECTIVE-DATE        PIC 9(8).
           05  EXCC-EFFECTIVE-DATE-R REDEFINES EXCC-EFFECTIVE-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-SURVEYOR-REF          PIC X(12).
           05  EXCC-FILLER          PIC X(29).
