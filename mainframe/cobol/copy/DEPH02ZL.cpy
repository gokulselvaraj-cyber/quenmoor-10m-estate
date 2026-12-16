      * ==================================================================
      * COPYBOOK : DEPH02ZL - IBERIA HULL DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPH02ZL.
           05  DEPH-REC-TYPE        PIC X(2).
           05  DEPH-DEPOT-NO              PIC X(12).
           05  DEPH-HULL-REF              PIC X(12).
           05  DEPH-SURVEYOR-REF          PIC X(12).
           05  DEPH-INSURED-NAME          PIC X(60).
           05  DEPH-CANCELLED-FLAG        PIC X.
           05  DEPH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPH-CURRENCY-CODE         PIC X(3).
           05  DEPH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPH-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPH-FILLER          PIC X(25).
