      * ==================================================================
      * COPYBOOK : INCI01SD - AMER INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI01SD.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(16).
           05  INCI-LIEN-FLAG             PIC X.
           05  INCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCI-SETTLEMENT-DATE       PIC 9(8).
           05  INCI-SETTLEMENT-DATE-R REDEFINES INCI-SETTLEMENT-DATE.
               10  INCI-YYYY  PIC 9(4).
               10  INCI-MM    PIC 99.
               10  INCI-DD    PIC 99.
           05  INCI-VESSEL-NAME           PIC X(40).
           05  INCI-CONTACT-EMAIL         PIC X(80).
           05  INCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCI-APPROVED-FLAG         PIC X.
           05  INCI-LINE-COUNT            PIC S9(9) COMP.
           05  INCI-PORT-OF-LOADING       PIC X(5).
           05  INCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCI-FILLER          PIC X(29).
