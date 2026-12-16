      * ==================================================================
      * COPYBOOK : PORP04LE - LEVANT PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP04LE.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(10).
           05  PORP-EXPIRY-DATE           PIC 9(8).
           05  PORP-EXPIRY-DATE-R REDEFINES PORP-EXPIRY-DATE.
               10  PORP-YYYY  PIC 9(4).
               10  PORP-MM    PIC 99.
               10  PORP-DD    PIC 99.
           05  PORP-SURVEYOR-REF          PIC X(12).
           05  PORP-INSURED-NAME          PIC X(60).
           05  PORP-PRIORITY              PIC S9(9) COMP.
           05  PORP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORP-VESSEL-NAME           PIC X(40).
           05  PORP-CURRENCY-CODE         PIC X(3).
           05  PORP-PORT-OF-LOADING       PIC X(5).
           05  PORP-PERIL-CODE            PIC X(4).
           05  PORP-STATUS-CODE           PIC X(3).
           05  PORP-LIEN-FLAG             PIC X.
           05  PORP-QUANTITY              PIC S9(9) COMP.
           05  PORP-FILLER          PIC X(18).
