      * ==================================================================
      * COPYBOOK : TRET05IK - EMEA1TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET05IK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(12).
           05  TRET-PRIORITY              PIC S9(9) COMP.
           05  TRET-EXPIRY-DATE           PIC 9(8).
           05  TRET-EXPIRY-DATE-R REDEFINES TRET-EXPIRY-DATE.
               10  TRET-YYYY  PIC 9(4).
               10  TRET-MM    PIC 99.
               10  TRET-DD    PIC 99.
           05  TRET-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRET-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRET-COUNTRY-CODE          PIC X(2).
           05  TRET-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRET-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRET-FILLER          PIC X(36).
