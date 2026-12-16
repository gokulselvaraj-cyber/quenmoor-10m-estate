      * ==================================================================
      * COPYBOOK : ADJI02UQ - IBERIA INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI02UQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(12).
           05  ADJI-CARGO-CLASS           PIC X(4).
           05  ADJI-CREATED-TS            PIC X(26).
           05  ADJI-EFFECTIVE-DATE        PIC 9(8).
           05  ADJI-EFFECTIVE-DATE-R REDEFINES ADJI-EFFECTIVE-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJI-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJI-INSURED-NAME          PIC X(60).
           05  ADJI-BROKER-REF            PIC X(14).
           05  ADJI-UPDATED-TS            PIC X(26).
           05  ADJI-FILLER          PIC X(18).
