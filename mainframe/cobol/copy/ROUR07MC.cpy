      * ==================================================================
      * COPYBOOK : ROUR07MC - IBERIA1REINSURANCE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUR07MC.
           05  ROUR-REC-TYPE        PIC X(2).
           05  ROUR-ROUTE-NO              PIC X(12).
           05  ROUR-REINSURANCE-REF       PIC X(12).
           05  ROUR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUR-STATUS-CODE           PIC X(3).
           05  ROUR-TREATY-REF            PIC X(12).
           05  ROUR-VESSEL-NAME           PIC X(40).
           05  ROUR-CONTACT-EMAIL         PIC X(80).
           05  ROUR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUR-EXPIRY-DATE           PIC 9(8).
           05  ROUR-EXPIRY-DATE-R REDEFINES ROUR-EXPIRY-DATE.
               10  ROUR-YYYY  PIC 9(4).
               10  ROUR-MM    PIC 99.
               10  ROUR-DD    PIC 99.
           05  ROUR-LINE-COUNT            PIC S9(9) COMP.
           05  ROUR-FILLER          PIC X(28).
