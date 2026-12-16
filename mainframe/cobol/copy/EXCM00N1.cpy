      * ==================================================================
      * COPYBOOK : EXCM00N1 - EMEA MARINE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCM00N1.
           05  EXCM-REC-TYPE        PIC X(2).
           05  EXCM-EXCLUSION-NO          PIC X(12).
           05  EXCM-MARINE-REF            PIC X(10).
           05  EXCM-REMARKS               PIC X(120).
           05  EXCM-SURVEYOR-REF          PIC X(12).
           05  EXCM-CURRENCY-CODE         PIC X(3).
           05  EXCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCM-CREATED-TS            PIC X(26).
           05  EXCM-CONTACT-EMAIL         PIC X(80).
           05  EXCM-TREATY-REF            PIC X(12).
           05  EXCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCM-CARGO-CLASS           PIC X(4).
           05  EXCM-BROKER-REF            PIC X(14).
           05  EXCM-LIEN-FLAG             PIC X.
           05  EXCM-SETTLEMENT-DATE       PIC 9(8).
           05  EXCM-SETTLEMENT-DATE-R REDEFINES EXCM-SETTLEMENT-DATE.
               10  EXCM-YYYY  PIC 9(4).
               10  EXCM-MM    PIC 99.
               10  EXCM-DD    PIC 99.
           05  EXCM-FILLER          PIC X(29).
