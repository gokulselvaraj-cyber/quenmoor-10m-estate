      * ==================================================================
      * COPYBOOK : PORI0662 - AMER1INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI0662.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(12).
           05  PORI-LINE-COUNT            PIC S9(9) COMP.
           05  PORI-SURVEYOR-REF          PIC X(12).
           05  PORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORI-EXPIRY-DATE           PIC 9(8).
           05  PORI-EXPIRY-DATE-R REDEFINES PORI-EXPIRY-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-PORT-OF-DISCHARGE     PIC X(5).
           05  PORI-CREATED-BY            PIC X(12).
           05  PORI-REMARKS               PIC X(120).
           05  PORI-QUANTITY              PIC S9(9) COMP.
           05  PORI-PERIL-CODE            PIC X(4).
           05  PORI-STATUS-CODE           PIC X(3).
           05  PORI-VESSEL-NAME           PIC X(40).
           05  PORI-SETTLEMENT-DATE       PIC 9(8).
           05  PORI-SETTLEMENT-DATE-R REDEFINES PORI-SETTLEMENT-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-FILLER          PIC X(18).
