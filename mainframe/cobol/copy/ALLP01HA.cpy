      * ==================================================================
      * COPYBOOK : ALLP01HA - APAC PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP01HA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(16).
           05  ALLP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLP-VESSEL-NAME           PIC X(40).
           05  ALLP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLP-PORT-OF-LOADING       PIC X(5).
           05  ALLP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLP-SETTLEMENT-DATE       PIC 9(8).
           05  ALLP-SETTLEMENT-DATE-R REDEFINES ALLP-SETTLEMENT-DATE.
               10  ALLP-YYYY  PIC 9(4).
               10  ALLP-MM    PIC 99.
               10  ALLP-DD    PIC 99.
           05  ALLP-FILLER          PIC X(38).
