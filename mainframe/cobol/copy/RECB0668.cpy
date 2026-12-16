      * ==================================================================
      * COPYBOOK : RECB0668 - AMER1BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB0668.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-REMARKS               PIC X(120).
           05  RECB-CREATED-BY            PIC X(12).
           05  RECB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECB-EXPIRY-DATE           PIC 9(8).
           05  RECB-EXPIRY-DATE-R REDEFINES RECB-EXPIRY-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-UPDATED-TS            PIC X(26).
           05  RECB-VOYAGE-REF            PIC X(16).
           05  RECB-PORT-OF-LOADING       PIC X(5).
           05  RECB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECB-PORT-OF-DISCHARGE     PIC X(5).
           05  RECB-FILLER          PIC X(24).
