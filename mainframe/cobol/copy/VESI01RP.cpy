      * ==================================================================
      * COPYBOOK : VESI01RP - AMER INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI01RP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(10).
           05  VESI-CREATED-TS            PIC X(26).
           05  VESI-SETTLEMENT-DATE       PIC 9(8).
           05  VESI-SETTLEMENT-DATE-R REDEFINES VESI-SETTLEMENT-DATE.
               10  VESI-YYYY  PIC 9(4).
               10  VESI-MM    PIC 99.
               10  VESI-DD    PIC 99.
           05  VESI-PERIL-CODE            PIC X(4).
           05  VESI-SURVEYOR-REF          PIC X(12).
           05  VESI-CONTACT-EMAIL         PIC X(80).
           05  VESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESI-LIEN-FLAG             PIC X.
           05  VESI-FILLER          PIC X(29).
