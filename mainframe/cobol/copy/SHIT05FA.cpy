      * ==================================================================
      * COPYBOOK : SHIT05FA - EMEA1TRANSIT SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIT05FA.
           05  SHIT-REC-TYPE        PIC X(2).
           05  SHIT-SHIPMENT-NO           PIC X(12).
           05  SHIT-TRANSIT-REF           PIC X(12).
           05  SHIT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIT-PRIORITY              PIC S9(9) COMP.
           05  SHIT-INSURED-NAME          PIC X(60).
           05  SHIT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIT-SETTLEMENT-DATE       PIC 9(8).
           05  SHIT-SETTLEMENT-DATE-R REDEFINES SHIT-SETTLEMENT-DATE.
               10  SHIT-YYYY  PIC 9(4).
               10  SHIT-MM    PIC 99.
               10  SHIT-DD    PIC 99.
           05  SHIT-STATUS-CODE           PIC X(3).
           05  SHIT-CONTACT-EMAIL         PIC X(80).
           05  SHIT-BROKER-REF            PIC X(14).
           05  SHIT-LIEN-FLAG             PIC X.
           05  SHIT-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIT-TREATY-REF            PIC X(12).
           05  SHIT-FILLER          PIC X(38).
