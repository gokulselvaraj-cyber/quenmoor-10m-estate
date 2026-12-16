      * ==================================================================
      * COPYBOOK : SHIT07NA - IBERIA1TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT07NA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(16).
           05  SHIT-APPROVED-FLAG         PIC X.
           05  SHIT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIT-LINE-COUNT            PIC S9(9) COMP.
           05  SHIT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIT-LIEN-FLAG             PIC X.
           05  SHIT-CREATED-BY            PIC X(12).
           05  SHIT-EXPIRY-DATE           PIC 9(8).
           05  SHIT-EXPIRY-DATE-R REDEFINES SHIT-EXPIRY-DATE.
               10  SHIT-YYYY  PIC 9(4).
               10  SHIT-MM    PIC 99.
               10  SHIT-DD    PIC 99.
           05  SHIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIT-BROKER-REF            PIC X(14).
           05  SHIT-PORT-OF-LOADING       PIC X(5).
           05  SHIT-TREATY-REF            PIC X(12).
           05  SHIT-FILLER          PIC X(38).
