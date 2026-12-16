      * ==================================================================
      * COPYBOOK : PERH05AV - EMEA1HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH05AV.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(16).
           05  PERH-CREATED-TS            PIC X(26).
           05  PERH-SURVEYOR-REF          PIC X(12).
           05  PERH-COUNTRY-CODE          PIC X(2).
           05  PERH-CREATED-BY            PIC X(12).
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-SETTLEMENT-DATE       PIC 9(8).
           05  PERH-SETTLEMENT-DATE-R REDEFINES PERH-SETTLEMENT-DATE.
               10  PERH-YYYY  PIC 9(4).
               10  PERH-MM    PIC 99.
               10  PERH-DD    PIC 99.
           05  PERH-VESSEL-NAME           PIC X(40).
           05  PERH-PORT-OF-DISCHARGE     PIC X(5).
           05  PERH-LINE-COUNT            PIC S9(9) COMP.
           05  PERH-PRIORITY              PIC S9(9) COMP.
           05  PERH-CANCELLED-FLAG        PIC X.
           05  PERH-FILLER          PIC X(23).
