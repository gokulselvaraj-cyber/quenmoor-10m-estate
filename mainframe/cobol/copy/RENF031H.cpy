      * ==================================================================
      * COPYBOOK : RENF031H - IBERIA FLEET RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENF031H.
           05  RENF-REC-TYPE        PIC X(2).
           05  RENF-RENEWAL-NO            PIC X(12).
           05  RENF-FLEET-REF             PIC X(16).
           05  RENF-CONTACT-EMAIL         PIC X(80).
           05  RENF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENF-CREATED-BY            PIC X(12).
           05  RENF-SURVEYOR-REF          PIC X(12).
           05  RENF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENF-EXPIRY-DATE           PIC 9(8).
           05  RENF-EXPIRY-DATE-R REDEFINES RENF-EXPIRY-DATE.
               10  RENF-YYYY  PIC 9(4).
               10  RENF-MM    PIC 99.
               10  RENF-DD    PIC 99.
           05  RENF-QUANTITY              PIC S9(9) COMP.
           05  RENF-FILLER          PIC X(21).
