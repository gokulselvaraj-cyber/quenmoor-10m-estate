      * ==================================================================
      * COPYBOOK : VOYT02K0 - NORDIC TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT02K0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-VOYAGE-REF            PIC X(16).
           05  VOYT-EFFECTIVE-DATE        PIC 9(8).
           05  VOYT-EFFECTIVE-DATE-R REDEFINES VOYT-EFFECTIVE-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-COUNTRY-CODE          PIC X(2).
           05  VOYT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYT-APPROVED-FLAG         PIC X.
           05  VOYT-LINE-COUNT            PIC S9(9) COMP.
           05  VOYT-LIEN-FLAG             PIC X.
           05  VOYT-UPDATED-TS            PIC X(26).
           05  VOYT-SURVEYOR-REF          PIC X(12).
           05  VOYT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYT-PORT-OF-DISCHARGE     PIC X(5).
           05  VOYT-BROKER-REF            PIC X(14).
           05  VOYT-FILLER          PIC X(16).
