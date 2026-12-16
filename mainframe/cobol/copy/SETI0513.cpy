      * ==================================================================
      * COPYBOOK : SETI0513 - EMEA1INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI0513.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(12).
           05  SETI-EXPIRY-DATE           PIC 9(8).
           05  SETI-EXPIRY-DATE-R REDEFINES SETI-EXPIRY-DATE.
               10  SETI-YYYY  PIC 9(4).
               10  SETI-MM    PIC 99.
               10  SETI-DD    PIC 99.
           05  SETI-BROKER-REF            PIC X(14).
           05  SETI-COUNTRY-CODE          PIC X(2).
           05  SETI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETI-SURVEYOR-REF          PIC X(12).
           05  SETI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETI-APPROVED-FLAG         PIC X.
           05  SETI-PERIL-CODE            PIC X(4).
           05  SETI-PRIORITY              PIC S9(9) COMP.
           05  SETI-UPDATED-TS            PIC X(26).
           05  SETI-CREATED-TS            PIC X(26).
           05  SETI-FILLER          PIC X(31).
