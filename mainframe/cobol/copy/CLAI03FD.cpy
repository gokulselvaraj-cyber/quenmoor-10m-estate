      * ==================================================================
      * COPYBOOK : CLAI03FD - GULF INLAND CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI03FD.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAIM-NO              PIC X(12).
           05  CLAI-INLAND-REF            PIC X(16).
           05  CLAI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAI-INSURED-NAME          PIC X(60).
           05  CLAI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAI-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-SURVEYOR-REF          PIC X(12).
           05  CLAI-EFFECTIVE-DATE        PIC 9(8).
           05  CLAI-EFFECTIVE-DATE-R REDEFINES CLAI-EFFECTIVE-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-PRIORITY              PIC S9(9) COMP.
           05  CLAI-LIEN-FLAG             PIC X.
           05  CLAI-UPDATED-TS            PIC X(26).
           05  CLAI-FILLER          PIC X(17).
