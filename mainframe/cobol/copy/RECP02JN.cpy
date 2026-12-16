      * ==================================================================
      * COPYBOOK : RECP02JN - NORDIC PROJECT RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECP02JN.
           05  RECP-REC-TYPE        PIC X(2).
           05  RECP-RECONCILIATION-NO     PIC X(12).
           05  RECP-PROJECT-REF           PIC X(16).
           05  RECP-CREATED-BY            PIC X(12).
           05  RECP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-EXPIRY-DATE           PIC 9(8).
           05  RECP-EXPIRY-DATE-R REDEFINES RECP-EXPIRY-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECP-APPROVED-FLAG         PIC X.
           05  RECP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECP-SETTLEMENT-DATE       PIC 9(8).
           05  RECP-SETTLEMENT-DATE-R REDEFINES RECP-SETTLEMENT-DATE.
               10  RECP-YYYY  PIC 9(4).
               10  RECP-MM    PIC 99.
               10  RECP-DD    PIC 99.
           05  RECP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECP-FILLER          PIC X(27).
