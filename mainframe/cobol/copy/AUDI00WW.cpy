      * ==================================================================
      * COPYBOOK : AUDI00WW - EMEA INLAND AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDI00WW.
           05  AUDI-REC-TYPE        PIC X(2).
           05  AUDI-AUDIT-NO              PIC X(12).
           05  AUDI-INLAND-REF            PIC X(12).
           05  AUDI-EXPIRY-DATE           PIC 9(8).
           05  AUDI-EXPIRY-DATE-R REDEFINES AUDI-EXPIRY-DATE.
               10  AUDI-YYYY  PIC 9(4).
               10  AUDI-MM    PIC 99.
               10  AUDI-DD    PIC 99.
           05  AUDI-CURRENCY-CODE         PIC X(3).
           05  AUDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDI-VESSEL-NAME           PIC X(40).
           05  AUDI-LIEN-FLAG             PIC X.
           05  AUDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDI-COUNTRY-CODE          PIC X(2).
           05  AUDI-PORT-OF-LOADING       PIC X(5).
           05  AUDI-CREATED-TS            PIC X(26).
           05  AUDI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDI-VOYAGE-REF            PIC X(16).
           05  AUDI-FILLER          PIC X(24).
