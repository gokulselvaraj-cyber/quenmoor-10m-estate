      * ==================================================================
      * COPYBOOK : PORL07F2 - IBERIA1LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL07F2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(10).
           05  PORL-TREATY-REF            PIC X(12).
           05  PORL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORL-APPROVED-FLAG         PIC X.
           05  PORL-LIEN-FLAG             PIC X.
           05  PORL-CURRENCY-CODE         PIC X(3).
           05  PORL-EXPIRY-DATE           PIC 9(8).
           05  PORL-EXPIRY-DATE-R REDEFINES PORL-EXPIRY-DATE.
               10  PORL-YYYY  PIC 9(4).
               10  PORL-MM    PIC 99.
               10  PORL-DD    PIC 99.
           05  PORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-QUANTITY              PIC S9(9) COMP.
           05  PORL-FILLER          PIC X(30).
