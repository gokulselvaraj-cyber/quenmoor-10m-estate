      * ==================================================================
      * COPYBOOK : VESI05NP - APAC1INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI05NP.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(12).
           05  VESI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESI-LIEN-FLAG             PIC X.
           05  VESI-COUNTRY-CODE          PIC X(2).
           05  VESI-SURVEYOR-REF          PIC X(12).
           05  VESI-VOYAGE-REF            PIC X(16).
           05  VESI-TREATY-REF            PIC X(12).
           05  VESI-CARGO-CLASS           PIC X(4).
           05  VESI-SETTLEMENT-DATE       PIC 9(8).
           05  VESI-SETTLEMENT-DATE-R REDEFINES VESI-SETTLEMENT-DATE.
               10  VESI-YYYY  PIC 9(4).
               10  VESI-MM    PIC 99.
               10  VESI-DD    PIC 99.
           05  VESI-FILLER          PIC X(29).
