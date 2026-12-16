      * ==================================================================
      * COPYBOOK : SALL04VL - LEVANT LIABILITY SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALL04VL.
           05  SALL-REC-TYPE        PIC X(2).
           05  SALL-SALVAGE-NO            PIC X(12).
           05  SALL-LIABILITY-REF         PIC X(16).
           05  SALL-SETTLEMENT-DATE       PIC 9(8).
           05  SALL-SETTLEMENT-DATE-R REDEFINES SALL-SETTLEMENT-DATE.
               10  SALL-YYYY  PIC 9(4).
               10  SALL-MM    PIC 99.
               10  SALL-DD    PIC 99.
           05  SALL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SALL-VESSEL-NAME           PIC X(40).
           05  SALL-UPDATED-TS            PIC X(26).
           05  SALL-CONTACT-EMAIL         PIC X(80).
           05  SALL-TREATY-REF            PIC X(12).
           05  SALL-CARGO-CLASS           PIC X(4).
           05  SALL-FILLER          PIC X(25).
