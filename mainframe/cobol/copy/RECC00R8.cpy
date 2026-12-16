      * ==================================================================
      * COPYBOOK : RECC00R8 - EMEA CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC00R8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(10).
           05  RECC-CREATED-BY            PIC X(12).
           05  RECC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-LIEN-FLAG             PIC X.
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-STATUS-CODE           PIC X(3).
           05  RECC-EXPIRY-DATE           PIC 9(8).
           05  RECC-EXPIRY-DATE-R REDEFINES RECC-EXPIRY-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-VOYAGE-REF            PIC X(16).
           05  RECC-FILLER          PIC X(36).
