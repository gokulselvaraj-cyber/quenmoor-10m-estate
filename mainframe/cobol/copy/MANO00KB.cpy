      * ==================================================================
      * COPYBOOK : MANO00KB - EMEA OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO00KB.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(12).
           05  MANO-SETTLEMENT-DATE       PIC 9(8).
           05  MANO-SETTLEMENT-DATE-R REDEFINES MANO-SETTLEMENT-DATE.
               10  MANO-YYYY  PIC 9(4).
               10  MANO-MM    PIC 99.
               10  MANO-DD    PIC 99.
           05  MANO-CONTACT-EMAIL         PIC X(80).
           05  MANO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANO-LIEN-FLAG             PIC X.
           05  MANO-PRIORITY              PIC S9(9) COMP.
           05  MANO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANO-UPDATED-TS            PIC X(26).
           05  MANO-FILLER          PIC X(27).
