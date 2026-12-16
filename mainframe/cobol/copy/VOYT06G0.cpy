      * ==================================================================
      * COPYBOOK : VOYT06G0 - AMER1TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT06G0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(10).
           05  VOYT-PERIL-CODE            PIC X(4).
           05  VOYT-CURRENCY-CODE         PIC X(3).
           05  VOYT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-EXPIRY-DATE           PIC 9(8).
           05  VOYT-EXPIRY-DATE-R REDEFINES VOYT-EXPIRY-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-TREATY-REF            PIC X(12).
           05  VOYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYT-EFFECTIVE-DATE        PIC 9(8).
           05  VOYT-EFFECTIVE-DATE-R REDEFINES VOYT-EFFECTIVE-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-STATUS-CODE           PIC X(3).
           05  VOYT-CREATED-TS            PIC X(26).
           05  VOYT-SETTLEMENT-DATE       PIC 9(8).
           05  VOYT-SETTLEMENT-DATE-R REDEFINES VOYT-SETTLEMENT-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-COUNTRY-CODE          PIC X(2).
           05  VOYT-FILLER          PIC X(16).
