      * ==================================================================
      * COPYBOOK : PERH00UV - EMEA HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH00UV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(12).
           05  PERH-STATUS-CODE           PIC X(3).
           05  PERH-CREATED-BY            PIC X(12).
           05  PERH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERH-SETTLEMENT-DATE       PIC 9(8).
           05  PERH-SETTLEMENT-DATE-R REDEFINES PERH-SETTLEMENT-DATE.
               10  PERH-YYYY  PIC 9(4).
               10  PERH-MM    PIC 99.
               10  PERH-DD    PIC 99.
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-APPROVED-FLAG         PIC X.
           05  PERH-CURRENCY-CODE         PIC X(3).
           05  PERH-CONTACT-EMAIL         PIC X(80).
           05  PERH-EFFECTIVE-DATE        PIC 9(8).
           05  PERH-EFFECTIVE-DATE-R REDEFINES PERH-EFFECTIVE-DATE.
               10  PERH-YYYY  PIC 9(4).
               10  PERH-MM    PIC 99.
               10  PERH-DD    PIC 99.
           05  PERH-PRIORITY              PIC S9(9) COMP.
           05  PERH-INSURED-NAME          PIC X(60).
           05  PERH-VESSEL-NAME           PIC X(40).
           05  PERH-FILLER          PIC X(23).
