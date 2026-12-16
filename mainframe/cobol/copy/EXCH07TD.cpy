      * ==================================================================
      * COPYBOOK : EXCH07TD - GULF1HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH07TD.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(16).
           05  EXCH-PORT-OF-LOADING       PIC X(5).
           05  EXCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCH-CANCELLED-FLAG        PIC X.
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-CONTACT-EMAIL         PIC X(80).
           05  EXCH-BROKER-REF            PIC X(14).
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-REMARKS               PIC X(120).
           05  EXCH-STATUS-CODE           PIC X(3).
           05  EXCH-FILLER          PIC X(17).
