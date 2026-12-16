      * ==================================================================
      * COPYBOOK : INSB082F - GULF1BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB082F.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(16).
           05  INSB-COUNTRY-CODE          PIC X(2).
           05  INSB-EXPIRY-DATE           PIC 9(8).
           05  INSB-EXPIRY-DATE-R REDEFINES INSB-EXPIRY-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSB-STATUS-CODE           PIC X(3).
           05  INSB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSB-VESSEL-NAME           PIC X(40).
           05  INSB-SETTLEMENT-DATE       PIC 9(8).
           05  INSB-SETTLEMENT-DATE-R REDEFINES INSB-SETTLEMENT-DATE.
               10  INSB-YYYY  PIC 9(4).
               10  INSB-MM    PIC 99.
               10  INSB-DD    PIC 99.
           05  INSB-PRIORITY              PIC S9(9) COMP.
           05  INSB-CARGO-CLASS           PIC X(4).
           05  INSB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSB-LIEN-FLAG             PIC X.
           05  INSB-FILLER          PIC X(31).
