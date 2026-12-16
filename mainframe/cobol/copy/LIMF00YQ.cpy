      * ==================================================================
      * COPYBOOK : LIMF00YQ - EMEA FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF00YQ.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(16).
           05  LIMF-SURVEYOR-REF          PIC X(12).
           05  LIMF-EFFECTIVE-DATE        PIC 9(8).
           05  LIMF-EFFECTIVE-DATE-R REDEFINES LIMF-EFFECTIVE-DATE.
               10  LIMF-YYYY  PIC 9(4).
               10  LIMF-MM    PIC 99.
               10  LIMF-DD    PIC 99.
           05  LIMF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMF-QUANTITY              PIC S9(9) COMP.
           05  LIMF-COUNTRY-CODE          PIC X(2).
           05  LIMF-LIEN-FLAG             PIC X.
           05  LIMF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMF-FILLER          PIC X(18).
