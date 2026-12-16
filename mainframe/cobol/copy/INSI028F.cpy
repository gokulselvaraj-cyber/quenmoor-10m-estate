      * ==================================================================
      * COPYBOOK : INSI028F - NORDIC INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI028F.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-PORT-OF-DISCHARGE     PIC X(5).
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSI-LINE-COUNT            PIC S9(9) COMP.
           05  INSI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSI-SURVEYOR-REF          PIC X(12).
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-FILLER          PIC X(31).
