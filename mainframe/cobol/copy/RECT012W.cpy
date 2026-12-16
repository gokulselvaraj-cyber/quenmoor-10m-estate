      * ==================================================================
      * COPYBOOK : RECT012W - EMEA TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT012W.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(16).
           05  RECT-PORT-OF-LOADING       PIC X(5).
           05  RECT-LINE-COUNT            PIC S9(9) COMP.
           05  RECT-PORT-OF-DISCHARGE     PIC X(5).
           05  RECT-PRIORITY              PIC S9(9) COMP.
           05  RECT-COUNTRY-CODE          PIC X(2).
           05  RECT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECT-BROKER-REF            PIC X(14).
           05  RECT-CANCELLED-FLAG        PIC X.
           05  RECT-EFFECTIVE-DATE        PIC 9(8).
           05  RECT-EFFECTIVE-DATE-R REDEFINES RECT-EFFECTIVE-DATE.
               10  RECT-YYYY  PIC 9(4).
               10  RECT-MM    PIC 99.
               10  RECT-DD    PIC 99.
           05  RECT-SURVEYOR-REF          PIC X(12).
           05  RECT-FILLER          PIC X(24).
