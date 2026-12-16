      * ==================================================================
      * COPYBOOK : INSP01QS - AMER PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP01QS.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-PRIORITY              PIC S9(9) COMP.
           05  INSP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSP-CURRENCY-CODE         PIC X(3).
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-QUANTITY              PIC S9(9) COMP.
           05  INSP-FILLER          PIC X(20).
