      * ==================================================================
      * COPYBOOK : WARM06UB - NORDIC1MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM06UB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(10).
           05  WARM-CREATED-TS            PIC X(26).
           05  WARM-SETTLEMENT-DATE       PIC 9(8).
           05  WARM-SETTLEMENT-DATE-R REDEFINES WARM-SETTLEMENT-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-PORT-OF-LOADING       PIC X(5).
           05  WARM-EXPIRY-DATE           PIC 9(8).
           05  WARM-EXPIRY-DATE-R REDEFINES WARM-EXPIRY-DATE.
               10  WARM-YYYY  PIC 9(4).
               10  WARM-MM    PIC 99.
               10  WARM-DD    PIC 99.
           05  WARM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-LIEN-FLAG             PIC X.
           05  WARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-REMARKS               PIC X(120).
           05  WARM-APPROVED-FLAG         PIC X.
           05  WARM-SURVEYOR-REF          PIC X(12).
           05  WARM-FILLER          PIC X(27).
