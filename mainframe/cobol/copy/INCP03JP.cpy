      * ==================================================================
      * COPYBOOK : INCP03JP - GULF PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP03JP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(12).
           05  INCP-APPROVED-FLAG         PIC X.
           05  INCP-CREATED-BY            PIC X(12).
           05  INCP-STATUS-CODE           PIC X(3).
           05  INCP-PRIORITY              PIC S9(9) COMP.
           05  INCP-CANCELLED-FLAG        PIC X.
           05  INCP-CREATED-TS            PIC X(26).
           05  INCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCP-VOYAGE-REF            PIC X(16).
           05  INCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCP-SETTLEMENT-DATE       PIC 9(8).
           05  INCP-SETTLEMENT-DATE-R REDEFINES INCP-SETTLEMENT-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCP-FILLER          PIC X(29).
