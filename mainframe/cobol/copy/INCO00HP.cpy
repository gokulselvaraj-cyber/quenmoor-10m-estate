      * ==================================================================
      * COPYBOOK : INCO00HP - OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO00HP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(16).
           05  INCO-LIEN-FLAG             PIC X.
           05  INCO-LINE-COUNT            PIC S9(9) COMP.
           05  INCO-PORT-OF-LOADING       PIC X(5).
           05  INCO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCO-BROKER-REF            PIC X(14).
           05  INCO-EFFECTIVE-DATE        PIC 9(8).
           05  INCO-EFFECTIVE-DATE-R REDEFINES INCO-EFFECTIVE-DATE.
               10  INCO-YYYY  PIC 9(4).
               10  INCO-MM    PIC 99.
               10  INCO-DD    PIC 99.
           05  INCO-TREATY-REF            PIC X(12).
           05  INCO-FILLER          PIC X(29).
