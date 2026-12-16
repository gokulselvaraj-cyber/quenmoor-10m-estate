      * ==================================================================
      * COPYBOOK : RECB0528 - EMEA1BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB0528.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-INSURED-NAME          PIC X(60).
           05  RECB-CURRENCY-CODE         PIC X(3).
           05  RECB-VOYAGE-REF            PIC X(16).
           05  RECB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-CONTACT-EMAIL         PIC X(80).
           05  RECB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECB-EFFECTIVE-DATE        PIC 9(8).
           05  RECB-EFFECTIVE-DATE-R REDEFINES RECB-EFFECTIVE-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-FILLER          PIC X(24).
