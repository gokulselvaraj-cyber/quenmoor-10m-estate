      * ==================================================================
      * COPYBOOK : EXCM07B1 - IBERIA1MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM07B1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(12).
           05  EXCM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCM-EXPIRY-DATE           PIC 9(8).
           05  EXCM-EXPIRY-DATE-R REDEFINES EXCM-EXPIRY-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-PERIL-CODE            PIC X(4).
           05  EXCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-FILLER          PIC X(29).
