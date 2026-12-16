      * ==================================================================
      * COPYBOOK : WARH06SN - NORDIC1HULL WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARH06SN.
           05  WARH-REC-TYPE        PIC X(2).
           05  WARH-WARRANTY-NO           PIC X(12).
           05  WARH-HULL-REF              PIC X(12).
           05  WARH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARH-PORT-OF-DISCHARGE     PIC X(5).
           05  WARH-VESSEL-NAME           PIC X(40).
           05  WARH-COUNTRY-CODE          PIC X(2).
           05  WARH-PERIL-CODE            PIC X(4).
           05  WARH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARH-SETTLEMENT-DATE       PIC 9(8).
           05  WARH-SETTLEMENT-DATE-R REDEFINES WARH-SETTLEMENT-DATE.
               10  WARH-YYYY  PIC 9(4).
               10  WARH-MM    PIC 99.
               10  WARH-DD    PIC 99.
           05  WARH-APPROVED-FLAG         PIC X.
           05  WARH-FILLER          PIC X(39).
