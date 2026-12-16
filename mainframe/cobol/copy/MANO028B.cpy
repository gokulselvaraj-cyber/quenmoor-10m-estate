      * ==================================================================
      * COPYBOOK : MANO028B - NORDIC OFFSHORE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANO028B.
           05  MANO-REC-TYPE        PIC X(2).
           05  MANO-MANIFEST-NO           PIC X(12).
           05  MANO-OFFSHORE-REF          PIC X(10).
           05  MANO-COUNTRY-CODE          PIC X(2).
           05  MANO-LIEN-FLAG             PIC X.
           05  MANO-QUANTITY              PIC S9(9) COMP.
           05  MANO-UPDATED-TS            PIC X(26).
           05  MANO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANO-APPROVED-FLAG         PIC X.
           05  MANO-VESSEL-NAME           PIC X(40).
           05  MANO-SURVEYOR-REF          PIC X(12).
           05  MANO-EXPIRY-DATE           PIC 9(8).
           05  MANO-EXPIRY-DATE-R REDEFINES MANO-EXPIRY-DATE.
               10  MANO-YYYY  PIC 9(4).
               10  MANO-MM    PIC 99.
               10  MANO-DD    PIC 99.
           05  MANO-PRIORITY              PIC S9(9) COMP.
           05  MANO-FILLER          PIC X(27).
