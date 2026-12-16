      * ==================================================================
      * COPYBOOK : ROUH02AO - NORDIC HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH02AO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(12).
           05  ROUH-SETTLEMENT-DATE       PIC 9(8).
           05  ROUH-SETTLEMENT-DATE-R REDEFINES ROUH-SETTLEMENT-DATE.
               10  ROUH-YYYY  PIC 9(4).
               10  ROUH-MM    PIC 99.
               10  ROUH-DD    PIC 99.
           05  ROUH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ROUH-QUANTITY              PIC S9(9) COMP.
           05  ROUH-LIEN-FLAG             PIC X.
           05  ROUH-CONTACT-EMAIL         PIC X(80).
           05  ROUH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUH-FILLER          PIC X(16).
