      * ==================================================================
      * COPYBOOK : WARM00QB - EMEA MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM00QB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(12).
           05  WARM-CREATED-TS            PIC X(26).
           05  WARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-EFFECTIVE-DATE        PIC 9(8).
           05  WARM-EFFECTIVE-DATE-R REDEFINES WARM-EFFECTIVE-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-QUANTITY              PIC S9(9) COMP.
           05  WARM-INSURED-NAME          PIC X(60).
           05  WARM-CURRENCY-CODE         PIC X(3).
           05  WARM-EXPIRY-DATE           PIC 9(8).
           05  WARM-EXPIRY-DATE-R REDEFINES WARM-EXPIRY-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARM-STATUS-CODE           PIC X(3).
           05  WARM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARM-VOYAGE-REF            PIC X(16).
           05  WARM-FILLER          PIC X(27).
