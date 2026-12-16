      * ==================================================================
      * COPYBOOK : EXCM07V1 - GULF1MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM07V1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(16).
           05  EXCM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-VOYAGE-REF            PIC X(16).
           05  EXCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCM-EXPIRY-DATE           PIC 9(8).
           05  EXCM-EXPIRY-DATE-R REDEFINES EXCM-EXPIRY-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-SETTLEMENT-DATE       PIC 9(8).
           05  EXCM-SETTLEMENT-DATE-R REDEFINES EXCM-SETTLEMENT-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-CREATED-BY            PIC X(12).
           05  EXCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCM-COUNTRY-CODE          PIC X(2).
           05  EXCM-UPDATED-TS            PIC X(26).
           05  EXCM-LINE-COUNT            PIC S9(9) COMP.
           05  EXCM-FILLER          PIC X(29).
