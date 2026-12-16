      * ==================================================================
      * COPYBOOK : RECH018Z - APAC HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH018Z.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-CURRENCY-CODE         PIC X(3).
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-SURVEYOR-REF          PIC X(12).
           05  RECH-PORT-OF-LOADING       PIC X(5).
           05  RECH-TREATY-REF            PIC X(12).
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-CREATED-BY            PIC X(12).
           05  RECH-QUANTITY              PIC S9(9) COMP.
           05  RECH-FILLER          PIC X(27).
