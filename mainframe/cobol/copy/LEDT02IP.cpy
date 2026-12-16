      * ==================================================================
      * COPYBOOK : LEDT02IP - NORDIC TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT02IP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(10).
           05  LEDT-SETTLEMENT-DATE       PIC 9(8).
           05  LEDT-SETTLEMENT-DATE-R REDEFINES LEDT-SETTLEMENT-DATE.
               10  LEDT-YYYY  PIC 9(4).
               10  LEDT-MM    PIC 99.
               10  LEDT-DD    PIC 99.
           05  LEDT-STATUS-CODE           PIC X(3).
           05  LEDT-CURRENCY-CODE         PIC X(3).
           05  LEDT-PRIORITY              PIC S9(9) COMP.
           05  LEDT-SURVEYOR-REF          PIC X(12).
           05  LEDT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDT-LINE-COUNT            PIC S9(9) COMP.
           05  LEDT-UPDATED-TS            PIC X(26).
           05  LEDT-REMARKS               PIC X(120).
           05  LEDT-VESSEL-NAME           PIC X(40).
           05  LEDT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDT-FILLER          PIC X(17).
