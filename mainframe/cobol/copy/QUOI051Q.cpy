      * ==================================================================
      * COPYBOOK : QUOI051Q - EMEA1INLAND QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOI051Q.
           05  QUOI-REC-TYPE        PIC X(2).
           05  QUOI-QUOTE-NO              PIC X(12).
           05  QUOI-INLAND-REF            PIC X(16).
           05  QUOI-EXPIRY-DATE           PIC 9(8).
           05  QUOI-EXPIRY-DATE-R REDEFINES QUOI-EXPIRY-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOI-APPROVED-FLAG         PIC X.
           05  QUOI-CONTACT-EMAIL         PIC X(80).
           05  QUOI-UPDATED-TS            PIC X(26).
           05  QUOI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOI-STATUS-CODE           PIC X(3).
           05  QUOI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOI-SETTLEMENT-DATE       PIC 9(8).
           05  QUOI-SETTLEMENT-DATE-R REDEFINES QUOI-SETTLEMENT-DATE.
               10  QUOI-YYYY  PIC 9(4).
               10  QUOI-MM    PIC 99.
               10  QUOI-DD    PIC 99.
           05  QUOI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOI-FILLER          PIC X(30).
