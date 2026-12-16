      * ==================================================================
      * COPYBOOK : POLI0410 - BALTIC INLAND POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLI0410.
           05  POLI-REC-TYPE        PIC X(2).
           05  POLI-POLICY-NO             PIC X(12).
           05  POLI-INLAND-REF            PIC X(12).
           05  POLI-EFFECTIVE-DATE        PIC 9(8).
           05  POLI-EFFECTIVE-DATE-R REDEFINES POLI-EFFECTIVE-DATE.
               10  POLI-YYYY  PIC 9(4).
               10  POLI-MM    PIC 99.
               10  POLI-DD    PIC 99.
           05  POLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLI-BROKER-REF            PIC X(14).
           05  POLI-APPROVED-FLAG         PIC X.
           05  POLI-PORT-OF-DISCHARGE     PIC X(5).
           05  POLI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLI-EXPIRY-DATE           PIC 9(8).
           05  POLI-EXPIRY-DATE-R REDEFINES POLI-EXPIRY-DATE.
               10  POLI-YYYY  PIC 9(4).
               10  POLI-MM    PIC 99.
               10  POLI-DD    PIC 99.
           05  POLI-FILLER          PIC X(28).
