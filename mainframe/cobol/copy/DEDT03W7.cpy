      * ==================================================================
      * COPYBOOK : DEDT03W7 - BALTIC TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT03W7.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(10).
           05  DEDT-BROKER-REF            PIC X(14).
           05  DEDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDT-VOYAGE-REF            PIC X(16).
           05  DEDT-CREATED-BY            PIC X(12).
           05  DEDT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDT-CONTACT-EMAIL         PIC X(80).
           05  DEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-CURRENCY-CODE         PIC X(3).
           05  DEDT-SURVEYOR-REF          PIC X(12).
           05  DEDT-SETTLEMENT-DATE       PIC 9(8).
           05  DEDT-SETTLEMENT-DATE-R REDEFINES DEDT-SETTLEMENT-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-FILLER          PIC X(23).
