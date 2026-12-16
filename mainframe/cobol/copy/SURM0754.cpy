      * ==================================================================
      * COPYBOOK : SURM0754 - NORDIC1MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM0754.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(12).
           05  SURM-PORT-OF-LOADING       PIC X(5).
           05  SURM-BROKER-REF            PIC X(14).
           05  SURM-CREATED-BY            PIC X(12).
           05  SURM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURM-COUNTRY-CODE          PIC X(2).
           05  SURM-SETTLEMENT-DATE       PIC 9(8).
           05  SURM-SETTLEMENT-DATE-R REDEFINES SURM-SETTLEMENT-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURM-PORT-OF-DISCHARGE     PIC X(5).
           05  SURM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURM-FILLER          PIC X(32).
