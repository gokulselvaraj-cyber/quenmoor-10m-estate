      * ==================================================================
      * COPYBOOK : SETP07WF - GULF1PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP07WF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(12).
           05  SETP-SETTLEMENT-DATE       PIC 9(8).
           05  SETP-SETTLEMENT-DATE-R REDEFINES SETP-SETTLEMENT-DATE.
               10  SETP-YYYY  PIC 9(4).
               10  SETP-MM    PIC 99.
               10  SETP-DD    PIC 99.
           05  SETP-PORT-OF-LOADING       PIC X(5).
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETP-BROKER-REF            PIC X(14).
           05  SETP-CREATED-BY            PIC X(12).
           05  SETP-VESSEL-NAME           PIC X(40).
           05  SETP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETP-PRIORITY              PIC S9(9) COMP.
           05  SETP-TREATY-REF            PIC X(12).
           05  SETP-CURRENCY-CODE         PIC X(3).
           05  SETP-FILLER          PIC X(31).
