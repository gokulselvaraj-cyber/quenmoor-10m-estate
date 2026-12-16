      * ==================================================================
      * COPYBOOK : INVF03NR - GULF FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF03NR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(12).
           05  INVF-EXPIRY-DATE           PIC 9(8).
           05  INVF-EXPIRY-DATE-R REDEFINES INVF-EXPIRY-DATE.
               10  INVF-YYYY  PIC 9(4).
               10  INVF-MM    PIC 99.
               10  INVF-DD    PIC 99.
           05  INVF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVF-PRIORITY              PIC S9(9) COMP.
           05  INVF-LIEN-FLAG             PIC X.
           05  INVF-STATUS-CODE           PIC X(3).
           05  INVF-PORT-OF-LOADING       PIC X(5).
           05  INVF-VESSEL-NAME           PIC X(40).
           05  INVF-CONTACT-EMAIL         PIC X(80).
           05  INVF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVF-APPROVED-FLAG         PIC X.
           05  INVF-FILLER          PIC X(31).
