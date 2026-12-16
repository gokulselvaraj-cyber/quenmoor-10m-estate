      * ==================================================================
      * COPYBOOK : ROUF04XO - LEVANT FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF04XO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(12).
           05  ROUF-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUF-EFFECTIVE-DATE        PIC 9(8).
           05  ROUF-EFFECTIVE-DATE-R REDEFINES ROUF-EFFECTIVE-DATE.
               10  ROUF-YYYY  PIC 9(4).
               10  ROUF-MM    PIC 99.
               10  ROUF-DD    PIC 99.
           05  ROUF-PORT-OF-LOADING       PIC X(5).
           05  ROUF-CREATED-BY            PIC X(12).
           05  ROUF-TREATY-REF            PIC X(12).
           05  ROUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-CONTACT-EMAIL         PIC X(80).
           05  ROUF-CREATED-TS            PIC X(26).
           05  ROUF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUF-FILLER          PIC X(28).
