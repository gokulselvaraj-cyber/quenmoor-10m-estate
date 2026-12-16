      * ==================================================================
      * COPYBOOK : RESI05DV - EMEA1INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI05DV.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(12).
           05  RESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESI-CONTACT-EMAIL         PIC X(80).
           05  RESI-EXPIRY-DATE           PIC 9(8).
           05  RESI-EXPIRY-DATE-R REDEFINES RESI-EXPIRY-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-QUANTITY              PIC S9(9) COMP.
           05  RESI-TREATY-REF            PIC X(12).
           05  RESI-CREATED-BY            PIC X(12).
           05  RESI-SETTLEMENT-DATE       PIC 9(8).
           05  RESI-SETTLEMENT-DATE-R REDEFINES RESI-SETTLEMENT-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESI-PRIORITY              PIC S9(9) COMP.
           05  RESI-FILLER          PIC X(35).
