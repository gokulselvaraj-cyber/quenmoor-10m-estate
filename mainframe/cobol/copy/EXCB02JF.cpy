      * ==================================================================
      * COPYBOOK : EXCB02JF - NORDIC BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB02JF.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(16).
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCB-EXPIRY-DATE           PIC 9(8).
           05  EXCB-EXPIRY-DATE-R REDEFINES EXCB-EXPIRY-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-CONTACT-EMAIL         PIC X(80).
           05  EXCB-QUANTITY              PIC S9(9) COMP.
           05  EXCB-CURRENCY-CODE         PIC X(3).
           05  EXCB-FILLER          PIC X(19).
