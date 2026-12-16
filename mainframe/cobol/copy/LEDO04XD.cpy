      * ==================================================================
      * COPYBOOK : LEDO04XD - LEVANT OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO04XD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(10).
           05  LEDO-STATUS-CODE           PIC X(3).
           05  LEDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDO-LIEN-FLAG             PIC X.
           05  LEDO-SETTLEMENT-DATE       PIC 9(8).
           05  LEDO-SETTLEMENT-DATE-R REDEFINES LEDO-SETTLEMENT-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-COUNTRY-CODE          PIC X(2).
           05  LEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDO-CONTACT-EMAIL         PIC X(80).
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-LINE-COUNT            PIC S9(9) COMP.
           05  LEDO-TREATY-REF            PIC X(12).
           05  LEDO-BROKER-REF            PIC X(14).
           05  LEDO-FILLER          PIC X(17).
