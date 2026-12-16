      * ==================================================================
      * COPYBOOK : VOYC050C - EMEA1CARGO VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYC050C.
           05  VOYC-REC-TYPE        PIC X(2).
           05  VOYC-VOYAGE-NO             PIC X(12).
           05  VOYC-CARGO-REF             PIC X(12).
           05  VOYC-PRIORITY              PIC S9(9) COMP.
           05  VOYC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYC-EFFECTIVE-DATE        PIC 9(8).
           05  VOYC-EFFECTIVE-DATE-R REDEFINES VOYC-EFFECTIVE-DATE.
               10  VOYC-YYYY  PIC 9(4).
               10  VOYC-MM    PIC 99.
               10  VOYC-DD    PIC 99.
           05  VOYC-LIEN-FLAG             PIC X.
           05  VOYC-CURRENCY-CODE         PIC X(3).
           05  VOYC-SURVEYOR-REF          PIC X(12).
           05  VOYC-TREATY-REF            PIC X(12).
           05  VOYC-FILLER          PIC X(28).
