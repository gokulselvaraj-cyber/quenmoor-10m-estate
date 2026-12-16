      * ==================================================================
      * COPYBOOK : VOYB07NC - IBERIA1BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB07NC.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(12).
           05  VOYB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYB-CREATED-TS            PIC X(26).
           05  VOYB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYB-CURRENCY-CODE         PIC X(3).
           05  VOYB-EFFECTIVE-DATE        PIC 9(8).
           05  VOYB-EFFECTIVE-DATE-R REDEFINES VOYB-EFFECTIVE-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYB-COUNTRY-CODE          PIC X(2).
           05  VOYB-LINE-COUNT            PIC S9(9) COMP.
           05  VOYB-INSURED-NAME          PIC X(60).
           05  VOYB-FILLER          PIC X(16).
