      * ==================================================================
      * COPYBOOK : EXPI02J9 - NORDIC INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI02J9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(16).
           05  EXPI-TREATY-REF            PIC X(12).
           05  EXPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPI-LIEN-FLAG             PIC X.
           05  EXPI-VESSEL-NAME           PIC X(40).
           05  EXPI-CONTACT-EMAIL         PIC X(80).
           05  EXPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPI-PERIL-CODE            PIC X(4).
           05  EXPI-EXPIRY-DATE           PIC 9(8).
           05  EXPI-EXPIRY-DATE-R REDEFINES EXPI-EXPIRY-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPI-FILLER          PIC X(37).
