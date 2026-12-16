      * ==================================================================
      * COPYBOOK : CURR06D3 - AMER1REINSURANCE CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURR06D3.
           05  CURR-REC-TYPE        PIC X(2).
           05  CURR-CURRENCY-NO           PIC X(12).
           05  CURR-REINSURANCE-REF       PIC X(16).
           05  CURR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURR-PORT-OF-LOADING       PIC X(5).
           05  CURR-SETTLEMENT-DATE       PIC 9(8).
           05  CURR-SETTLEMENT-DATE-R REDEFINES CURR-SETTLEMENT-DATE.
               10  CURR-YYYY  PIC 9(4).
               10  CURR-MM    PIC 99.
               10  CURR-DD    PIC 99.
           05  CURR-STATUS-CODE           PIC X(3).
           05  CURR-CURRENCY-CODE         PIC X(3).
           05  CURR-BROKER-REF            PIC X(14).
           05  CURR-SURVEYOR-REF          PIC X(12).
           05  CURR-CONTACT-EMAIL         PIC X(80).
           05  CURR-TREATY-REF            PIC X(12).
           05  CURR-EFFECTIVE-DATE        PIC 9(8).
           05  CURR-EFFECTIVE-DATE-R REDEFINES CURR-EFFECTIVE-DATE.
               10  CURR-YYYY  PIC 9(4).
               10  CURR-MM    PIC 99.
               10  CURR-DD    PIC 99.
           05  CURR-FILLER          PIC X(31).
