      * ==================================================================
      * COPYBOOK : SALM06WX - NORDIC1MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM06WX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(10).
           05  SALM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-VOYAGE-REF            PIC X(16).
           05  SALM-CREATED-TS            PIC X(26).
           05  SALM-LIEN-FLAG             PIC X.
           05  SALM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALM-PORT-OF-DISCHARGE     PIC X(5).
           05  SALM-PERIL-CODE            PIC X(4).
           05  SALM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALM-SURVEYOR-REF          PIC X(12).
           05  SALM-EFFECTIVE-DATE        PIC 9(8).
           05  SALM-EFFECTIVE-DATE-R REDEFINES SALM-EFFECTIVE-DATE.
               10  SALM-YYYY  PIC 9(4).
               10  SALM-MM    PIC 99.
               10  SALM-DD    PIC 99.
           05  SALM-FILLER          PIC X(25).
