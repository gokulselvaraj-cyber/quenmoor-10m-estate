      * ==================================================================
      * COPYBOOK : PERI00Y7 - EMEA INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI00Y7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(12).
           05  PERI-QUANTITY              PIC S9(9) COMP.
           05  PERI-REMARKS               PIC X(120).
           05  PERI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERI-VOYAGE-REF            PIC X(16).
           05  PERI-CONTACT-EMAIL         PIC X(80).
           05  PERI-EFFECTIVE-DATE        PIC 9(8).
           05  PERI-EFFECTIVE-DATE-R REDEFINES PERI-EFFECTIVE-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-PORT-OF-DISCHARGE     PIC X(5).
           05  PERI-PERIL-CODE            PIC X(4).
           05  PERI-EXPIRY-DATE           PIC 9(8).
           05  PERI-EXPIRY-DATE-R REDEFINES PERI-EXPIRY-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-FILLER          PIC X(23).
