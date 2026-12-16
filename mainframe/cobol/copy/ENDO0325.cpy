      * ==================================================================
      * COPYBOOK : ENDO0325 - IBERIA OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO0325.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(16).
           05  ENDO-TREATY-REF            PIC X(12).
           05  ENDO-SETTLEMENT-DATE       PIC 9(8).
           05  ENDO-SETTLEMENT-DATE-R REDEFINES ENDO-SETTLEMENT-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-CREATED-BY            PIC X(12).
           05  ENDO-INSURED-NAME          PIC X(60).
           05  ENDO-VESSEL-NAME           PIC X(40).
           05  ENDO-BROKER-REF            PIC X(14).
           05  ENDO-SURVEYOR-REF          PIC X(12).
           05  ENDO-LIEN-FLAG             PIC X.
           05  ENDO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDO-FILLER          PIC X(21).
