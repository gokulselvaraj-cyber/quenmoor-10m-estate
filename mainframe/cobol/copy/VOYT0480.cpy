      * ==================================================================
      * COPYBOOK : VOYT0480 - BALTIC TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT0480.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(12).
           05  VOYT-EXPIRY-DATE           PIC 9(8).
           05  VOYT-EXPIRY-DATE-R REDEFINES VOYT-EXPIRY-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-VESSEL-NAME           PIC X(40).
           05  VOYT-CARGO-CLASS           PIC X(4).
           05  VOYT-PERIL-CODE            PIC X(4).
           05  VOYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYT-CURRENCY-CODE         PIC X(3).
           05  VOYT-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYT-FILLER          PIC X(16).
