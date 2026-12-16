      * ==================================================================
      * COPYBOOK : INSM03AR - IBERIA MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM03AR.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(10).
           05  INSM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-PRIORITY              PIC S9(9) COMP.
           05  INSM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-PORT-OF-DISCHARGE     PIC X(5).
           05  INSM-LINE-COUNT            PIC S9(9) COMP.
           05  INSM-CURRENCY-CODE         PIC X(3).
           05  INSM-SURVEYOR-REF          PIC X(12).
           05  INSM-EFFECTIVE-DATE        PIC 9(8).
           05  INSM-EFFECTIVE-DATE-R REDEFINES INSM-EFFECTIVE-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-FILLER          PIC X(19).
