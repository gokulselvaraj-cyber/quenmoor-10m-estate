      * ==================================================================
      * COPYBOOK : MANM01TB - AMER MARINE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANM01TB.
           05  MANM-REC-TYPE        PIC X(2).
           05  MANM-MANIFEST-NO           PIC X(12).
           05  MANM-MARINE-REF            PIC X(10).
           05  MANM-PORT-OF-DISCHARGE     PIC X(5).
           05  MANM-LIEN-FLAG             PIC X.
           05  MANM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANM-EXPIRY-DATE           PIC 9(8).
           05  MANM-EXPIRY-DATE-R REDEFINES MANM-EXPIRY-DATE.
               10  MANM-YYYY  PIC 9(4).
               10  MANM-MM    PIC 99.
               10  MANM-DD    PIC 99.
           05  MANM-UPDATED-TS            PIC X(26).
           05  MANM-VESSEL-NAME           PIC X(40).
           05  MANM-CREATED-BY            PIC X(12).
           05  MANM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANM-LINE-COUNT            PIC S9(9) COMP.
           05  MANM-CONTACT-EMAIL         PIC X(80).
           05  MANM-TREATY-REF            PIC X(12).
           05  MANM-FILLER          PIC X(39).
