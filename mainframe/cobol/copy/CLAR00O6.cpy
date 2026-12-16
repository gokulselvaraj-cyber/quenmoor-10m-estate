      * ==================================================================
      * COPYBOOK : CLAR00O6 - EMEA REINSURANCE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR00O6.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAUSE-NO             PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(16).
           05  CLAR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAR-REMARKS               PIC X(120).
           05  CLAR-PERIL-CODE            PIC X(4).
           05  CLAR-SETTLEMENT-DATE       PIC 9(8).
           05  CLAR-SETTLEMENT-DATE-R REDEFINES CLAR-SETTLEMENT-DATE.
               10  CLAR-YYYY  PIC 9(4).
               10  CLAR-MM    PIC 99.
               10  CLAR-DD    PIC 99.
           05  CLAR-PORT-OF-LOADING       PIC X(5).
           05  CLAR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAR-TREATY-REF            PIC X(12).
           05  CLAR-VESSEL-NAME           PIC X(40).
           05  CLAR-LIEN-FLAG             PIC X.
           05  CLAR-FILLER          PIC X(22).
