      * ==================================================================
      * COPYBOOK : LEDR00CD - REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR00CD.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(16).
           05  LEDR-STATUS-CODE           PIC X(3).
           05  LEDR-CREATED-BY            PIC X(12).
           05  LEDR-PORT-OF-LOADING       PIC X(5).
           05  LEDR-INSURED-NAME          PIC X(60).
           05  LEDR-EXPIRY-DATE           PIC 9(8).
           05  LEDR-EXPIRY-DATE-R REDEFINES LEDR-EXPIRY-DATE.
               10  LEDR-YYYY  PIC 9(4).
               10  LEDR-MM    PIC 99.
               10  LEDR-DD    PIC 99.
           05  LEDR-CURRENCY-CODE         PIC X(3).
           05  LEDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDR-TREATY-REF            PIC X(12).
           05  LEDR-UPDATED-TS            PIC X(26).
           05  LEDR-FILLER          PIC X(29).
