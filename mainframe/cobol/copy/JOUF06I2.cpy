      * ==================================================================
      * COPYBOOK : JOUF06I2 - AMER1FLEET JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUF06I2.
           05  JOUF-REC-TYPE        PIC X(2).
           05  JOUF-JOURNAL-NO            PIC X(12).
           05  JOUF-FLEET-REF             PIC X(16).
           05  JOUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUF-VESSEL-NAME           PIC X(40).
           05  JOUF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUF-EXPIRY-DATE           PIC 9(8).
           05  JOUF-EXPIRY-DATE-R REDEFINES JOUF-EXPIRY-DATE.
               10  JOUF-YYYY  PIC 9(4).
               10  JOUF-MM    PIC 99.
               10  JOUF-DD    PIC 99.
           05  JOUF-BROKER-REF            PIC X(14).
           05  JOUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUF-VOYAGE-REF            PIC X(16).
           05  JOUF-QUANTITY              PIC S9(9) COMP.
           05  JOUF-FILLER          PIC X(18).
