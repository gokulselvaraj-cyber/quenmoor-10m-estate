      * ==================================================================
      * COPYBOOK : ENDH00DH - HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH00DH.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(12).
           05  ENDH-INSURED-NAME          PIC X(60).
           05  ENDH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDH-QUANTITY              PIC S9(9) COMP.
           05  ENDH-STATUS-CODE           PIC X(3).
           05  ENDH-BROKER-REF            PIC X(14).
           05  ENDH-CURRENCY-CODE         PIC X(3).
           05  ENDH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDH-CANCELLED-FLAG        PIC X.
           05  ENDH-LIEN-FLAG             PIC X.
           05  ENDH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDH-FILLER          PIC X(21).
