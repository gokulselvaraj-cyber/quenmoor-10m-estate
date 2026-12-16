      * ==================================================================
      * COPYBOOK : PORO07NE - IBERIA1OFFSHORE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORO07NE.
           05  PORO-REC-TYPE        PIC X(2).
           05  PORO-PORT-NO               PIC X(12).
           05  PORO-OFFSHORE-REF          PIC X(10).
           05  PORO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORO-UPDATED-TS            PIC X(26).
           05  PORO-CONTACT-EMAIL         PIC X(80).
           05  PORO-CURRENCY-CODE         PIC X(3).
           05  PORO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORO-APPROVED-FLAG         PIC X.
           05  PORO-SURVEYOR-REF          PIC X(12).
           05  PORO-REMARKS               PIC X(120).
           05  PORO-INSURED-NAME          PIC X(60).
           05  PORO-SETTLEMENT-DATE       PIC 9(8).
           05  PORO-SETTLEMENT-DATE-R REDEFINES PORO-SETTLEMENT-DATE.
               10  PORO-YYYY  PIC 9(4).
               10  PORO-MM    PIC 99.
               10  PORO-DD    PIC 99.
           05  PORO-FILLER          PIC X(18).
