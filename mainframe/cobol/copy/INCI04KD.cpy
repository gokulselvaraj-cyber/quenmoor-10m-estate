      * ==================================================================
      * COPYBOOK : INCI04KD - LEVANT INLAND INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCI04KD.
           05  INCI-REC-TYPE        PIC X(2).
           05  INCI-INCIDENT-NO           PIC X(12).
           05  INCI-INLAND-REF            PIC X(12).
           05  INCI-EXPIRY-DATE           PIC 9(8).
           05  INCI-EXPIRY-DATE-R REDEFINES INCI-EXPIRY-DATE.
               10  INCI-YYYY  PIC 9(4).
               10  INCI-MM    PIC 99.
               10  INCI-DD    PIC 99.
           05  INCI-PORT-OF-LOADING       PIC X(5).
           05  INCI-STATUS-CODE           PIC X(3).
           05  INCI-LINE-COUNT            PIC S9(9) COMP.
           05  INCI-BROKER-REF            PIC X(14).
           05  INCI-APPROVED-FLAG         PIC X.
           05  INCI-PORT-OF-DISCHARGE     PIC X(5).
           05  INCI-FILLER          PIC X(29).
