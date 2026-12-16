      * ==================================================================
      * COPYBOOK : LINO04PU - LEVANT OFFSHORE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINO04PU.
           05  LINO-REC-TYPE        PIC X(2).
           05  LINO-LINESLIP-NO           PIC X(12).
           05  LINO-OFFSHORE-REF          PIC X(10).
           05  LINO-COUNTRY-CODE          PIC X(2).
           05  LINO-PORT-OF-LOADING       PIC X(5).
           05  LINO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINO-STATUS-CODE           PIC X(3).
           05  LINO-SURVEYOR-REF          PIC X(12).
           05  LINO-QUANTITY              PIC S9(9) COMP.
           05  LINO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINO-CURRENCY-CODE         PIC X(3).
           05  LINO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINO-FILLER          PIC X(34).
