      * ==================================================================
      * COPYBOOK : VOYT00C0 - TRANSIT VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYT00C0.
           05  VOYT-REC-TYPE        PIC X(2).
           05  VOYT-VOYAGE-NO             PIC X(12).
           05  VOYT-TRANSIT-REF           PIC X(16).
           05  VOYT-APPROVED-FLAG         PIC X.
           05  VOYT-CONTACT-EMAIL         PIC X(80).
           05  VOYT-PORT-OF-LOADING       PIC X(5).
           05  VOYT-COUNTRY-CODE          PIC X(2).
           05  VOYT-INSURED-NAME          PIC X(60).
           05  VOYT-LIEN-FLAG             PIC X.
           05  VOYT-LINE-COUNT            PIC S9(9) COMP.
           05  VOYT-SURVEYOR-REF          PIC X(12).
           05  VOYT-SETTLEMENT-DATE       PIC 9(8).
           05  VOYT-SETTLEMENT-DATE-R REDEFINES VOYT-SETTLEMENT-DATE.
               10  VOYT-YYYY  PIC 9(4).
               10  VOYT-MM    PIC 99.
               10  VOYT-DD    PIC 99.
           05  VOYT-FILLER          PIC X(16).
