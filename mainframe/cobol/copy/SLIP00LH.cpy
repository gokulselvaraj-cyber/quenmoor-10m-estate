      * ==================================================================
      * COPYBOOK : SLIP00LH - EMEA PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP00LH.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(12).
           05  SLIP-CURRENCY-CODE         PIC X(3).
           05  SLIP-QUANTITY              PIC S9(9) COMP.
           05  SLIP-PORT-OF-LOADING       PIC X(5).
           05  SLIP-CREATED-BY            PIC X(12).
           05  SLIP-LINE-COUNT            PIC S9(9) COMP.
           05  SLIP-INSURED-NAME          PIC X(60).
           05  SLIP-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIP-EFFECTIVE-DATE        PIC 9(8).
           05  SLIP-EFFECTIVE-DATE-R REDEFINES SLIP-EFFECTIVE-DATE.
               10  SLIP-YYYY  PIC 9(4).
               10  SLIP-MM    PIC 99.
               10  SLIP-DD    PIC 99.
           05  SLIP-STATUS-CODE           PIC X(3).
           05  SLIP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIP-CANCELLED-FLAG        PIC X.
           05  SLIP-FILLER          PIC X(21).
