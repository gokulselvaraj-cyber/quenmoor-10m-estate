      * ==================================================================
      * COPYBOOK : SLII03A5 - IBERIA INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII03A5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(16).
           05  SLII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLII-EXPIRY-DATE           PIC 9(8).
           05  SLII-EXPIRY-DATE-R REDEFINES SLII-EXPIRY-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLII-VOYAGE-REF            PIC X(16).
           05  SLII-BROKER-REF            PIC X(14).
           05  SLII-QUANTITY              PIC S9(9) COMP.
           05  SLII-TREATY-REF            PIC X(12).
           05  SLII-FILLER          PIC X(21).
