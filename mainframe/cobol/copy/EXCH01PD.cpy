      * ==================================================================
      * COPYBOOK : EXCH01PD - AMER HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH01PD.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-QUANTITY              PIC S9(9) COMP.
           05  EXCH-UPDATED-TS            PIC X(26).
           05  EXCH-CONTACT-EMAIL         PIC X(80).
           05  EXCH-VOYAGE-REF            PIC X(16).
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(17).
