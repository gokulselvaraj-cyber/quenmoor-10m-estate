      * ==================================================================
      * COPYBOOK : LIMO05GE - EMEA1OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO05GE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(10).
           05  LIMO-REMARKS               PIC X(120).
           05  LIMO-LIEN-FLAG             PIC X.
           05  LIMO-PRIORITY              PIC S9(9) COMP.
           05  LIMO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMO-VOYAGE-REF            PIC X(16).
           05  LIMO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMO-PORT-OF-LOADING       PIC X(5).
           05  LIMO-EFFECTIVE-DATE        PIC 9(8).
           05  LIMO-EFFECTIVE-DATE-R REDEFINES LIMO-EFFECTIVE-DATE.
               10  LIMO-YYYY  PIC 9(4).
               10  LIMO-MM    PIC 99.
               10  LIMO-DD    PIC 99.
           05  LIMO-CANCELLED-FLAG        PIC X.
           05  LIMO-APPROVED-FLAG         PIC X.
           05  LIMO-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMO-FILLER          PIC X(30).
