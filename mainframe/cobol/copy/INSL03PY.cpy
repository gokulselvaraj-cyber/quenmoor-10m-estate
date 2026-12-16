      * ==================================================================
      * COPYBOOK : INSL03PY - GULF LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL03PY.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-CURRENCY-CODE         PIC X(3).
           05  INSL-TREATY-REF            PIC X(12).
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-LIEN-FLAG             PIC X.
           05  INSL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSL-PRIORITY              PIC S9(9) COMP.
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-EXPIRY-DATE           PIC 9(8).
           05  INSL-EXPIRY-DATE-R REDEFINES INSL-EXPIRY-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-APPROVED-FLAG         PIC X.
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-EFFECTIVE-DATE        PIC 9(8).
           05  INSL-EFFECTIVE-DATE-R REDEFINES INSL-EFFECTIVE-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-FILLER          PIC X(38).
