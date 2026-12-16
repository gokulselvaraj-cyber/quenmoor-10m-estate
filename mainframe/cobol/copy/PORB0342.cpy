      * ==================================================================
      * COPYBOOK : PORB0342 - IBERIA BROKER PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORB0342.
           05  PORB-REC-TYPE        PIC X(2).
           05  PORB-PORT-NO               PIC X(12).
           05  PORB-BROKER-REF            PIC X(12).
           05  PORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORB-VOYAGE-REF            PIC X(16).
           05  PORB-TREATY-REF            PIC X(12).
           05  PORB-CREATED-BY            PIC X(12).
           05  PORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-PRIORITY              PIC S9(9) COMP.
           05  PORB-CANCELLED-FLAG        PIC X.
           05  PORB-EXPIRY-DATE           PIC 9(8).
           05  PORB-EXPIRY-DATE-R REDEFINES PORB-EXPIRY-DATE.
               10  PORB-YYYY  PIC 9(4).
               10  PORB-MM    PIC 99.
               10  PORB-DD    PIC 99.
           05  PORB-PERIL-CODE            PIC X(4).
           05  PORB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORB-STATUS-CODE           PIC X(3).
           05  PORB-FILLER          PIC X(18).
