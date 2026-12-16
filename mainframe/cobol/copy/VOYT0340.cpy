      * ==================================================================
      * COPYBOOK : VOYT0340 - IBERIA TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT0340.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-EXPIRY-DATE           PIC 9(8).
           05  VOYT-EXPIRY-DATE-R REDEFINES VOYT-EXPIRY-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-EFFECTIVE-DATE        PIC 9(8).
           05  VOYT-EFFECTIVE-DATE-R REDEFINES VOYT-EFFECTIVE-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-CARGO-CLASS           PIC X(4).
           05  VOYT-BROKER-REF            PIC X(14).
           05  VOYT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYT-CREATED-BY            PIC X(12).
           05  VOYT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-STATUS-CODE           PIC X(3).
           05  VOYT-PERIL-CODE            PIC X(4).
           05  VOYT-PRIORITY              PIC S9(9) COMP.
           05  VOYT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYT-FILLER          PIC X(16).
