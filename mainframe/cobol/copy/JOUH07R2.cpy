      * ==================================================================
      * COPYBOOK : JOUH07R2 - IBERIA1HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH07R2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(12).
           05  JOUH-SETTLEMENT-DATE       PIC 9(8).
           05  JOUH-SETTLEMENT-DATE-R REDEFINES JOUH-SETTLEMENT-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-VESSEL-NAME           PIC X(40).
           05  JOUH-PORT-OF-LOADING       PIC X(5).
           05  JOUH-EXPIRY-DATE           PIC 9(8).
           05  JOUH-EXPIRY-DATE-R REDEFINES JOUH-EXPIRY-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUH-QUANTITY              PIC S9(9) COMP.
           05  JOUH-STATUS-CODE           PIC X(3).
           05  JOUH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUH-INSURED-NAME          PIC X(60).
           05  JOUH-REMARKS               PIC X(120).
           05  JOUH-FILLER          PIC X(30).
