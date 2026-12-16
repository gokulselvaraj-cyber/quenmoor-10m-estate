      * ==================================================================
      * COPYBOOK : PORO05FE - EMEA1OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO05FE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(10).
           05  PORO-LIEN-FLAG             PIC X.
           05  PORO-SURVEYOR-REF          PIC X(12).
           05  PORO-INSURED-NAME          PIC X(60).
           05  PORO-CURRENCY-CODE         PIC X(3).
           05  PORO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORO-PORT-OF-DISCHARGE     PIC X(5).
           05  PORO-SETTLEMENT-DATE       PIC 9(8).
           05  PORO-SETTLEMENT-DATE-R REDEFINES PORO-SETTLEMENT-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORO-STATUS-CODE           PIC X(3).
           05  PORO-PERIL-CODE            PIC X(4).
           05  PORO-FILLER          PIC X(18).
