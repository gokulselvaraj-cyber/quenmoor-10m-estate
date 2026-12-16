      * ==================================================================
      * COPYBOOK : REFT07T7 - GULF1TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT07T7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(16).
           05  REFT-LINE-COUNT            PIC S9(9) COMP.
           05  REFT-VOYAGE-REF            PIC X(16).
           05  REFT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFT-CURRENCY-CODE         PIC X(3).
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-CREATED-TS            PIC X(26).
           05  REFT-BROKER-REF            PIC X(14).
           05  REFT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-STATUS-CODE           PIC X(3).
           05  REFT-LIEN-FLAG             PIC X.
           05  REFT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-FILLER          PIC X(35).
