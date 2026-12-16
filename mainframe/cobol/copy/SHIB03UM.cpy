      * ==================================================================
      * COPYBOOK : SHIB03UM - GULF BROKER SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIB03UM.
           05  SHIB-REC-TYPE        PIC X(2).
           05  SHIB-SHIPMENT-NO           PIC X(12).
           05  SHIB-BROKER-REF            PIC X(12).
           05  SHIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SHIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SHIB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIB-EFFECTIVE-DATE        PIC 9(8).
           05  SHIB-EFFECTIVE-DATE-R REDEFINES SHIB-EFFECTIVE-DATE.
               10  SHIB-YYYY  PIC 9(4).
               10  SHIB-MM    PIC 99.
               10  SHIB-DD    PIC 99.
           05  SHIB-LINE-COUNT            PIC S9(9) COMP.
           05  SHIB-CONTACT-EMAIL         PIC X(80).
           05  SHIB-CREATED-TS            PIC X(26).
           05  SHIB-FILLER          PIC X(38).
