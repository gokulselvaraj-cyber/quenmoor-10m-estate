      * ==================================================================
      * COPYBOOK : ACCI081M - GULF1INLAND ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCI081M.
           05  ACCI-REC-TYPE        PIC X(2).
           05  ACCI-ACCUMULATION-NO       PIC X(12).
           05  ACCI-INLAND-REF            PIC X(16).
           05  ACCI-BROKER-REF            PIC X(14).
           05  ACCI-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCI-EXPIRY-DATE           PIC 9(8).
           05  ACCI-EXPIRY-DATE-R REDEFINES ACCI-EXPIRY-DATE.
               10  ACCI-YYYY  PIC 9(4).
               10  ACCI-MM    PIC 99.
               10  ACCI-DD    PIC 99.
           05  ACCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCI-STATUS-CODE           PIC X(3).
           05  ACCI-CURRENCY-CODE         PIC X(3).
           05  ACCI-VESSEL-NAME           PIC X(40).
           05  ACCI-CONTACT-EMAIL         PIC X(80).
           05  ACCI-VOYAGE-REF            PIC X(16).
           05  ACCI-FILLER          PIC X(26).
