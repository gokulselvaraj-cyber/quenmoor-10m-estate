      * ==================================================================
      * COPYBOOK : VOYT04S0 - LEVANT TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT04S0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-EFFECTIVE-DATE        PIC 9(8).
           05  VOYT-EFFECTIVE-DATE-R REDEFINES VOYT-EFFECTIVE-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-REMARKS               PIC X(120).
           05  VOYT-PORT-OF-LOADING       PIC X(5).
           05  VOYT-VOYAGE-REF            PIC X(16).
           05  VOYT-CARGO-CLASS           PIC X(4).
           05  VOYT-BROKER-REF            PIC X(14).
           05  VOYT-CANCELLED-FLAG        PIC X.
           05  VOYT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYT-FILLER          PIC X(16).
