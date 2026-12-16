      * ==================================================================
      * COPYBOOK : POLT047O - BALTIC TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT047O.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(10).
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-PRIORITY              PIC S9(9) COMP.
           05  POLT-CURRENCY-CODE         PIC X(3).
           05  POLT-EXPIRY-DATE           PIC 9(8).
           05  POLT-EXPIRY-DATE-R REDEFINES POLT-EXPIRY-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLT-CONTACT-EMAIL         PIC X(80).
           05  POLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLT-SETTLEMENT-DATE       PIC 9(8).
           05  POLT-SETTLEMENT-DATE-R REDEFINES POLT-SETTLEMENT-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-VESSEL-NAME           PIC X(40).
           05  POLT-CREATED-BY            PIC X(12).
           05  POLT-LIEN-FLAG             PIC X.
           05  POLT-FILLER          PIC X(28).
