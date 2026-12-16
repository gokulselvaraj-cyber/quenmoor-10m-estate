      * ==================================================================
      * COPYBOOK : SLIH04UT - LEVANT HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH04UT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(16).
           05  SLIH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIH-STATUS-CODE           PIC X(3).
           05  SLIH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIH-CONTACT-EMAIL         PIC X(80).
           05  SLIH-CURRENCY-CODE         PIC X(3).
           05  SLIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIH-CANCELLED-FLAG        PIC X.
           05  SLIH-CREATED-TS            PIC X(26).
           05  SLIH-FILLER          PIC X(21).
