      * ==================================================================
      * COPYBOOK : VOYT0700 - NORDIC1TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT0700.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-VESSEL-NAME           PIC X(40).
           05  VOYT-CURRENCY-CODE         PIC X(3).
           05  VOYT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYT-CREATED-TS            PIC X(26).
           05  VOYT-VOYAGE-REF            PIC X(16).
           05  VOYT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-SETTLEMENT-DATE       PIC 9(8).
           05  VOYT-SETTLEMENT-DATE-R REDEFINES VOYT-SETTLEMENT-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYT-APPROVED-FLAG         PIC X.
           05  VOYT-FILLER          PIC X(16).
