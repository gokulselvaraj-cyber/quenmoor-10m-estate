      * ==================================================================
      * COPYBOOK : INSS03Y3 - BALTIC STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS03Y3.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-LINE-COUNT            PIC S9(9) COMP.
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-PRIORITY              PIC S9(9) COMP.
           05  INSS-FILLER          PIC X(19).
