      * ==================================================================
      * COPYBOOK : VOYT01G0 - APAC TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT01G0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(12).
           05  VOYT-QUANTITY              PIC S9(9) COMP.
           05  VOYT-LIEN-FLAG             PIC X.
           05  VOYT-UPDATED-TS            PIC X(26).
           05  VOYT-REMARKS               PIC X(120).
           05  VOYT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYT-INSURED-NAME          PIC X(60).
           05  VOYT-SETTLEMENT-DATE       PIC 9(8).
           05  VOYT-SETTLEMENT-DATE-R REDEFINES VOYT-SETTLEMENT-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYT-VOYAGE-REF            PIC X(16).
           05  VOYT-PORT-OF-LOADING       PIC X(5).
           05  VOYT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYT-CANCELLED-FLAG        PIC X.
           05  VOYT-FILLER          PIC X(16).
