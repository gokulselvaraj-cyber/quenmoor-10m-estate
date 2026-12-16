      * ==================================================================
      * COPYBOOK : RESI01HV - APAC INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI01HV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(10).
           05  RESI-EFFECTIVE-DATE        PIC 9(8).
           05  RESI-EFFECTIVE-DATE-R REDEFINES RESI-EFFECTIVE-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-CURRENCY-CODE         PIC X(3).
           05  RESI-REMARKS               PIC X(120).
           05  RESI-VOYAGE-REF            PIC X(16).
           05  RESI-LINE-COUNT            PIC S9(9) COMP.
           05  RESI-CREATED-TS            PIC X(26).
           05  RESI-LIEN-FLAG             PIC X.
           05  RESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-INSURED-NAME          PIC X(60).
           05  RESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESI-STATUS-CODE           PIC X(3).
           05  RESI-FILLER          PIC X(35).
