      * ==================================================================
      * COPYBOOK : EXCH06PD - NORDIC1HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH06PD.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-CREATED-BY            PIC X(12).
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-TREATY-REF            PIC X(12).
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-EFFECTIVE-DATE        PIC 9(8).
           05  EXCH-EFFECTIVE-DATE-R REDEFINES EXCH-EFFECTIVE-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-FILLER          PIC X(17).
