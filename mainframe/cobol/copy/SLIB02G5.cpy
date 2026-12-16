      * ==================================================================
      * COPYBOOK : SLIB02G5 - NORDIC BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB02G5.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(16).
           05  SLIB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIB-SETTLEMENT-DATE       PIC 9(8).
           05  SLIB-SETTLEMENT-DATE-R REDEFINES SLIB-SETTLEMENT-DATE.
               10  SLIB-YYYY  PIC 9(4).
               10  SLIB-MM    PIC 99.
               10  SLIB-DD    PIC 99.
           05  SLIB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIB-QUANTITY              PIC S9(9) COMP.
           05  SLIB-STATUS-CODE           PIC X(3).
           05  SLIB-VOYAGE-REF            PIC X(16).
           05  SLIB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIB-FILLER          PIC X(21).
