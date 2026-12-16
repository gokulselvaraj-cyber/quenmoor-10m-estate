      * ==================================================================
      * COPYBOOK : PORF05XQ - APAC1FLEET PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORF05XQ.
           05  PORF-REC-TYPE        PIC X(2).
           05  PORF-PORT-NO               PIC X(12).
           05  PORF-FLEET-REF             PIC X(16).
           05  PORF-TREATY-REF            PIC X(12).
           05  PORF-VOYAGE-REF            PIC X(16).
           05  PORF-CREATED-TS            PIC X(26).
           05  PORF-CREATED-BY            PIC X(12).
           05  PORF-SETTLEMENT-DATE       PIC 9(8).
           05  PORF-SETTLEMENT-DATE-R REDEFINES PORF-SETTLEMENT-DATE.
               10  PORF-YYYY  PIC 9(4).
               10  PORF-MM    PIC 99.
               10  PORF-DD    PIC 99.
           05  PORF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORF-STATUS-CODE           PIC X(3).
           05  PORF-VESSEL-NAME           PIC X(40).
           05  PORF-PERIL-CODE            PIC X(4).
           05  PORF-CANCELLED-FLAG        PIC X.
           05  PORF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORF-FILLER          PIC X(30).
