      * ==================================================================
      * COPYBOOK : ALLT06KM - AMER1TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT06KM.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(12).
           05  ALLT-VOYAGE-REF            PIC X(16).
           05  ALLT-CURRENCY-CODE         PIC X(3).
           05  ALLT-APPROVED-FLAG         PIC X.
           05  ALLT-LIEN-FLAG             PIC X.
           05  ALLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLT-EXPIRY-DATE           PIC 9(8).
           05  ALLT-EXPIRY-DATE-R REDEFINES ALLT-EXPIRY-DATE.
               10  ALLT-YYYY  PIC 9(4).
               10  ALLT-MM    PIC 99.
               10  ALLT-DD    PIC 99.
           05  ALLT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLT-PORT-OF-LOADING       PIC X(5).
           05  ALLT-PRIORITY              PIC S9(9) COMP.
           05  ALLT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLT-FILLER          PIC X(38).
