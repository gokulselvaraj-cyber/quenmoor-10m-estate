      * ==================================================================
      * COPYBOOK : INCS05Q1 - APAC1STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS05Q1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(10).
           05  INCS-VESSEL-NAME           PIC X(40).
           05  INCS-PRIORITY              PIC S9(9) COMP.
           05  INCS-CURRENCY-CODE         PIC X(3).
           05  INCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCS-COUNTRY-CODE          PIC X(2).
           05  INCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-INSURED-NAME          PIC X(60).
           05  INCS-VOYAGE-REF            PIC X(16).
           05  INCS-EFFECTIVE-DATE        PIC 9(8).
           05  INCS-EFFECTIVE-DATE-R REDEFINES INCS-EFFECTIVE-DATE.
               10  INCS-YYYY  PIC 9(4).
               10  INCS-MM    PIC 99.
               10  INCS-DD    PIC 99.
           05  INCS-PORT-OF-DISCHARGE     PIC X(5).
           05  INCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-QUANTITY              PIC S9(9) COMP.
           05  INCS-FILLER          PIC X(17).
