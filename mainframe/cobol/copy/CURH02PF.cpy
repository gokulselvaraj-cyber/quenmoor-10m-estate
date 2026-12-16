      * ==================================================================
      * COPYBOOK : CURH02PF - NORDIC HULL CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURH02PF.
           05  CURH-REC-TYPE        PIC X(2).
           05  CURH-CURRENCY-NO           PIC X(12).
           05  CURH-HULL-REF              PIC X(16).
           05  CURH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURH-PORT-OF-LOADING       PIC X(5).
           05  CURH-STATUS-CODE           PIC X(3).
           05  CURH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CURH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURH-SETTLEMENT-DATE       PIC 9(8).
           05  CURH-SETTLEMENT-DATE-R REDEFINES CURH-SETTLEMENT-DATE.
               10  CURH-YYYY  PIC 9(4).
               10  CURH-MM    PIC 99.
               10  CURH-DD    PIC 99.
           05  CURH-INSURED-NAME          PIC X(60).
           05  CURH-APPROVED-FLAG         PIC X.
           05  CURH-CARGO-CLASS           PIC X(4).
           05  CURH-FILLER          PIC X(19).
