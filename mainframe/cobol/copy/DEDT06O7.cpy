      * ==================================================================
      * COPYBOOK : DEDT06O7 - NORDIC1TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT06O7.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(12).
           05  DEDT-SETTLEMENT-DATE       PIC 9(8).
           05  DEDT-SETTLEMENT-DATE-R REDEFINES DEDT-SETTLEMENT-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-LIEN-FLAG             PIC X.
           05  DEDT-PORT-OF-LOADING       PIC X(5).
           05  DEDT-BROKER-REF            PIC X(14).
           05  DEDT-LINE-COUNT            PIC S9(9) COMP.
           05  DEDT-CANCELLED-FLAG        PIC X.
           05  DEDT-COUNTRY-CODE          PIC X(2).
           05  DEDT-FILLER          PIC X(23).
