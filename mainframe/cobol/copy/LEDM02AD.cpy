      * ==================================================================
      * COPYBOOK : LEDM02AD - NORDIC MARINE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDM02AD.
           05  LEDM-REC-TYPE        PIC X(2).
           05  LEDM-LEDGER-NO             PIC X(12).
           05  LEDM-MARINE-REF            PIC X(10).
           05  LEDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDM-EFFECTIVE-DATE        PIC 9(8).
           05  LEDM-EFFECTIVE-DATE-R REDEFINES LEDM-EFFECTIVE-DATE.
               10  LEDM-YYYY  PIC 9(4).
               10  LEDM-MM    PIC 99.
               10  LEDM-DD    PIC 99.
           05  LEDM-VESSEL-NAME           PIC X(40).
           05  LEDM-LIEN-FLAG             PIC X.
           05  LEDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDM-QUANTITY              PIC S9(9) COMP.
           05  LEDM-SURVEYOR-REF          PIC X(12).
           05  LEDM-CREATED-TS            PIC X(26).
           05  LEDM-UPDATED-TS            PIC X(26).
           05  LEDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDM-CONTACT-EMAIL         PIC X(80).
           05  LEDM-FILLER          PIC X(29).
