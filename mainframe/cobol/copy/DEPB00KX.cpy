      * ==================================================================
      * COPYBOOK : DEPB00KX - EMEA BROKER DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPB00KX.
           05  DEPB-REC-TYPE        PIC X(2).
           05  DEPB-DEPOT-NO              PIC X(12).
           05  DEPB-BROKER-REF            PIC X(16).
           05  DEPB-INSURED-NAME          PIC X(60).
           05  DEPB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPB-COUNTRY-CODE          PIC X(2).
           05  DEPB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPB-CANCELLED-FLAG        PIC X.
           05  DEPB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPB-SETTLEMENT-DATE       PIC 9(8).
           05  DEPB-SETTLEMENT-DATE-R REDEFINES DEPB-SETTLEMENT-DATE.
               10  DEPB-YYYY  PIC 9(4).
               10  DEPB-MM    PIC 99.
               10  DEPB-DD    PIC 99.
           05  DEPB-PORT-OF-LOADING       PIC X(5).
           05  DEPB-LINE-COUNT            PIC S9(9) COMP.
           05  DEPB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPB-FILLER          PIC X(25).
