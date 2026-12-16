      * ==================================================================
      * COPYBOOK : VESI00NP - EMEA INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI00NP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(16).
           05  VESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESI-VOYAGE-REF            PIC X(16).
           05  VESI-INSURED-NAME          PIC X(60).
           05  VESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESI-EXPIRY-DATE           PIC 9(8).
           05  VESI-EXPIRY-DATE-R REDEFINES VESI-EXPIRY-DATE.
               10  VESI-YYYY  PIC 9(4).
               10  VESI-MM    PIC 99.
               10  VESI-DD    PIC 99.
           05  VESI-UPDATED-TS            PIC X(26).
           05  VESI-QUANTITY              PIC S9(9) COMP.
           05  VESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESI-APPROVED-FLAG         PIC X.
           05  VESI-FILLER          PIC X(29).
