      * ==================================================================
      * COPYBOOK : POLT033O - IBERIA TRANSIT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLT033O.
           05  POLT-REC-TYPE        PIC X(2).
           05  POLT-POLICY-NO             PIC X(12).
           05  POLT-TRANSIT-REF           PIC X(16).
           05  POLT-CONTACT-EMAIL         PIC X(80).
           05  POLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  POLT-CARGO-CLASS           PIC X(4).
           05  POLT-EXPIRY-DATE           PIC 9(8).
           05  POLT-EXPIRY-DATE-R REDEFINES POLT-EXPIRY-DATE.
               10  POLT-YYYY  PIC 9(4).
               10  POLT-MM    PIC 99.
               10  POLT-DD    PIC 99.
           05  POLT-PORT-OF-LOADING       PIC X(5).
           05  POLT-UPDATED-TS            PIC X(26).
           05  POLT-TREATY-REF            PIC X(12).
           05  POLT-CREATED-BY            PIC X(12).
           05  POLT-FILLER          PIC X(28).
