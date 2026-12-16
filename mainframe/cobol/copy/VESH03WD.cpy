      * ==================================================================
      * COPYBOOK : VESH03WD - BALTIC HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH03WD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(10).
           05  VESH-EFFECTIVE-DATE        PIC 9(8).
           05  VESH-EFFECTIVE-DATE-R REDEFINES VESH-EFFECTIVE-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESH-QUANTITY              PIC S9(9) COMP.
           05  VESH-VOYAGE-REF            PIC X(16).
           05  VESH-BROKER-REF            PIC X(14).
           05  VESH-CARGO-CLASS           PIC X(4).
           05  VESH-FILLER          PIC X(29).
