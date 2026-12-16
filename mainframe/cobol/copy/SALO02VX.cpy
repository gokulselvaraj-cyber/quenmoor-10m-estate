      * ==================================================================
      * COPYBOOK : SALO02VX - IBERIA OFFSHORE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALO02VX.
           05  SALO-REC-TYPE        PIC X(2).
           05  SALO-SALVAGE-NO            PIC X(12).
           05  SALO-OFFSHORE-REF          PIC X(12).
           05  SALO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALO-COUNTRY-CODE          PIC X(2).
           05  SALO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-APPROVED-FLAG         PIC X.
           05  SALO-SURVEYOR-REF          PIC X(12).
           05  SALO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALO-EFFECTIVE-DATE        PIC 9(8).
           05  SALO-EFFECTIVE-DATE-R REDEFINES SALO-EFFECTIVE-DATE.
               10  SALO-YYYY  PIC 9(4).
               10  SALO-MM    PIC 99.
               10  SALO-DD    PIC 99.
           05  SALO-STATUS-CODE           PIC X(3).
           05  SALO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SALO-PRIORITY              PIC S9(9) COMP.
           05  SALO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALO-FILLER          PIC X(37).
