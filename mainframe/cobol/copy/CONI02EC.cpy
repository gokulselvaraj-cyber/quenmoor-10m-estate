      * ==================================================================
      * COPYBOOK : CONI02EC - NORDIC INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI02EC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-LIEN-FLAG             PIC X.
           05  CONI-EFFECTIVE-DATE        PIC 9(8).
           05  CONI-EFFECTIVE-DATE-R REDEFINES CONI-EFFECTIVE-DATE.
               10  CONI-YYYY  PIC 9(4).
               10  CONI-MM    PIC 99.
               10  CONI-DD    PIC 99.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-SURVEYOR-REF          PIC X(12).
           05  CONI-BROKER-REF            PIC X(14).
           05  CONI-VOYAGE-REF            PIC X(16).
           05  CONI-LINE-COUNT            PIC S9(9) COMP.
           05  CONI-FILLER          PIC X(28).
