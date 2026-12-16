      * ==================================================================
      * COPYBOOK : SLIB07G5 - IBERIA1BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB07G5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(10).
           05  SLIB-VESSEL-NAME           PIC X(40).
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIB-EFFECTIVE-DATE        PIC 9(8).
           05  SLIB-EFFECTIVE-DATE-R REDEFINES SLIB-EFFECTIVE-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIB-COUNTRY-CODE          PIC X(2).
           05  SLIB-FILLER          PIC X(21).
