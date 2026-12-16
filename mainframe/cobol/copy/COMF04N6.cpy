      * ==================================================================
      * COPYBOOK : COMF04N6 - LEVANT FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF04N6.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(12).
           05  COMF-VESSEL-NAME           PIC X(40).
           05  COMF-CREATED-TS            PIC X(26).
           05  COMF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMF-EXPIRY-DATE           PIC 9(8).
           05  COMF-EXPIRY-DATE-R REDEFINES COMF-EXPIRY-DATE.
               10  COMF-YYYY  PIC 9(4).
               10  COMF-MM    PIC 99.
               10  COMF-DD    PIC 99.
           05  COMF-TREATY-REF            PIC X(12).
           05  COMF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMF-VOYAGE-REF            PIC X(16).
           05  COMF-PRIORITY              PIC S9(9) COMP.
           05  COMF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMF-COUNTRY-CODE          PIC X(2).
           05  COMF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COMF-FILLER          PIC X(34).
