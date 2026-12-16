      * ==================================================================
      * COPYBOOK : VOYH05M0 - APAC1HULL VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYH05M0.
           05  VOYH-REC-TYPE        PIC X(2).
           05  VOYH-VOYAGE-NO             PIC X(12).
           05  VOYH-HULL-REF              PIC X(16).
           05  VOYH-PRIORITY              PIC S9(9) COMP.
           05  VOYH-EXPIRY-DATE           PIC 9(8).
           05  VOYH-EXPIRY-DATE-R REDEFINES VOYH-EXPIRY-DATE.
               10  VOYH-YYYY  PIC 9(4).
               10  VOYH-MM    PIC 99.
               10  VOYH-DD    PIC 99.
           05  VOYH-CREATED-TS            PIC X(26).
           05  VOYH-TREATY-REF            PIC X(12).
           05  VOYH-CREATED-BY            PIC X(12).
           05  VOYH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYH-VOYAGE-REF            PIC X(16).
           05  VOYH-INSURED-NAME          PIC X(60).
           05  VOYH-FILLER          PIC X(16).
