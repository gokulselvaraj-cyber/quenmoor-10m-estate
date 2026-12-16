      * ==================================================================
      * COPYBOOK : EXCC010F - EMEA CARGO EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC010F.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCESS-NO             PIC X(12).
           05  EXCC-CARGO-REF             PIC X(10).
           05  EXCC-PERIL-CODE            PIC X(4).
           05  EXCC-LIEN-FLAG             PIC X.
           05  EXCC-QUANTITY              PIC S9(9) COMP.
           05  EXCC-PORT-OF-LOADING       PIC X(5).
           05  EXCC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCC-EFFECTIVE-DATE        PIC 9(8).
           05  EXCC-EFFECTIVE-DATE-R REDEFINES EXCC-EFFECTIVE-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-LINE-COUNT            PIC S9(9) COMP.
           05  EXCC-PRIORITY              PIC S9(9) COMP.
           05  EXCC-TREATY-REF            PIC X(12).
           05  EXCC-REMARKS               PIC X(120).
           05  EXCC-BROKER-REF            PIC X(14).
           05  EXCC-FILLER          PIC X(31).
