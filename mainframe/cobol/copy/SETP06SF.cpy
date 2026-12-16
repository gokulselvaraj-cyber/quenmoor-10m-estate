      * ==================================================================
      * COPYBOOK : SETP06SF - NORDIC1PROJECT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETP06SF.
           05  SETP-REC-TYPE        PIC X(2).
           05  SETP-SETTLEMENT-NO         PIC X(12).
           05  SETP-PROJECT-REF           PIC X(16).
           05  SETP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETP-QUANTITY              PIC S9(9) COMP.
           05  SETP-CURRENCY-CODE         PIC X(3).
           05  SETP-STATUS-CODE           PIC X(3).
           05  SETP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETP-CREATED-BY            PIC X(12).
           05  SETP-PRIORITY              PIC S9(9) COMP.
           05  SETP-PORT-OF-DISCHARGE     PIC X(5).
           05  SETP-FILLER          PIC X(31).
