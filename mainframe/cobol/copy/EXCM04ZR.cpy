      * ==================================================================
      * COPYBOOK : EXCM04ZR - LEVANT MARINE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM04ZR.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCESS-NO             PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-EXPIRY-DATE           PIC 9(8).
           05  EXCM-EXPIRY-DATE-R REDEFINES EXCM-EXPIRY-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-INSURED-NAME          PIC X(60).
           05  EXCM-APPROVED-FLAG         PIC X.
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-PORT-OF-LOADING       PIC X(5).
           05  EXCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCM-FILLER          PIC X(31).
