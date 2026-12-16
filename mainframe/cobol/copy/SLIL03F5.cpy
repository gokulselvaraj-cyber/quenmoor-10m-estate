      * ==================================================================
      * COPYBOOK : SLIL03F5 - GULF LIABILITY SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIL03F5.
           05  SLIL-REC-TYPE        PIC X(2).
           05  SLIL-SLIP-NO               PIC X(12).
           05  SLIL-LIABILITY-REF         PIC X(16).
           05  SLIL-BROKER-REF            PIC X(14).
           05  SLIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIL-STATUS-CODE           PIC X(3).
           05  SLIL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIL-CREATED-TS            PIC X(26).
           05  SLIL-APPROVED-FLAG         PIC X.
           05  SLIL-LIEN-FLAG             PIC X.
           05  SLIL-CURRENCY-CODE         PIC X(3).
           05  SLIL-FILLER          PIC X(33).
