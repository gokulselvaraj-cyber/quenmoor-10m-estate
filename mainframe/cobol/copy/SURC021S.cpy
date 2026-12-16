      * ==================================================================
      * COPYBOOK : SURC021S - AMER CARGO SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURC021S.
           05  SURC-REC-TYPE        PIC X(2).
           05  SURC-SURVEYOR-NO           PIC X(12).
           05  SURC-CARGO-REF             PIC X(16).
           05  SURC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-EFFECTIVE-DATE        PIC 9(8).
           05  SURC-EFFECTIVE-DATE-R REDEFINES SURC-EFFECTIVE-DATE.
               10  SURC-YYYY  PIC 9(4).
               10  SURC-MM    PIC 99.
               10  SURC-DD    PIC 99.
           05  SURC-INSURED-NAME          PIC X(60).
           05  SURC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURC-VOYAGE-REF            PIC X(16).
           05  SURC-STATUS-CODE           PIC X(3).
           05  SURC-VESSEL-NAME           PIC X(40).
           05  SURC-FILLER          PIC X(32).
