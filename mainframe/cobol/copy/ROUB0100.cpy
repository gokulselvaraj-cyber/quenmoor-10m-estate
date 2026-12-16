      * ==================================================================
      * COPYBOOK : ROUB0100 - EMEA BROKER ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUB0100.
           05  ROUB-REC-TYPE        PIC X(2).
           05  ROUB-ROUTE-NO              PIC X(12).
           05  ROUB-BROKER-REF            PIC X(16).
           05  ROUB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUB-CONTACT-EMAIL         PIC X(80).
           05  ROUB-STATUS-CODE           PIC X(3).
           05  ROUB-EFFECTIVE-DATE        PIC 9(8).
           05  ROUB-EFFECTIVE-DATE-R REDEFINES ROUB-EFFECTIVE-DATE.
               10  ROUB-YYYY  PIC 9(4).
               10  ROUB-MM    PIC 99.
               10  ROUB-DD    PIC 99.
           05  ROUB-QUANTITY              PIC S9(9) COMP.
           05  ROUB-CREATED-BY            PIC X(12).
           05  ROUB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUB-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUB-FILLER          PIC X(16).
