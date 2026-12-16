      * ==================================================================
      * COPYBOOK : POLH02TO - IBERIA HULL POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLH02TO.
           05  POLH-REC-TYPE        PIC X(2).
           05  POLH-POLICY-NO             PIC X(12).
           05  POLH-HULL-REF              PIC X(10).
           05  POLH-PRIORITY              PIC S9(9) COMP.
           05  POLH-APPROVED-FLAG         PIC X.
           05  POLH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLH-CONTACT-EMAIL         PIC X(80).
           05  POLH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLH-EXPIRY-DATE           PIC 9(8).
           05  POLH-EXPIRY-DATE-R REDEFINES POLH-EXPIRY-DATE.
               10  POLH-YYYY  PIC 9(4).
               10  POLH-MM    PIC 99.
               10  POLH-DD    PIC 99.
           05  POLH-STATUS-CODE           PIC X(3).
           05  POLH-CURRENCY-CODE         PIC X(3).
           05  POLH-REMARKS               PIC X(120).
           05  POLH-EFFECTIVE-DATE        PIC 9(8).
           05  POLH-EFFECTIVE-DATE-R REDEFINES POLH-EFFECTIVE-DATE.
               10  POLH-YYYY  PIC 9(4).
               10  POLH-MM    PIC 99.
               10  POLH-DD    PIC 99.
           05  POLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLH-FILLER          PIC X(28).
