      * ==================================================================
      * COPYBOOK : AUDM06Z8 - NORDIC1MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM06Z8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(16).
           05  AUDM-SETTLEMENT-DATE       PIC 9(8).
           05  AUDM-SETTLEMENT-DATE-R REDEFINES AUDM-SETTLEMENT-DATE.
               10  AUDM-YYYY  PIC 9(4).
               10  AUDM-MM    PIC 99.
               10  AUDM-DD    PIC 99.
           05  AUDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDM-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDM-APPROVED-FLAG         PIC X.
           05  AUDM-CARGO-CLASS           PIC X(4).
           05  AUDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDM-CREATED-BY            PIC X(12).
           05  AUDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDM-TREATY-REF            PIC X(12).
           05  AUDM-CONTACT-EMAIL         PIC X(80).
           05  AUDM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDM-FILLER          PIC X(36).
