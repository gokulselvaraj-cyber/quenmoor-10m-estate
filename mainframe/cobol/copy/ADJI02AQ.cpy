      * ==================================================================
      * COPYBOOK : ADJI02AQ - NORDIC INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI02AQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(10).
           05  ADJI-QUANTITY              PIC S9(9) COMP.
           05  ADJI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJI-VESSEL-NAME           PIC X(40).
           05  ADJI-INSURED-NAME          PIC X(60).
           05  ADJI-CANCELLED-FLAG        PIC X.
           05  ADJI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJI-SETTLEMENT-DATE       PIC 9(8).
           05  ADJI-SETTLEMENT-DATE-R REDEFINES ADJI-SETTLEMENT-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-STATUS-CODE           PIC X(3).
           05  ADJI-FILLER          PIC X(18).
