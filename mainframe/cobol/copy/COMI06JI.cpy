      * ==================================================================
      * COPYBOOK : COMI06JI - AMER1INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI06JI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(16).
           05  COMI-PORT-OF-DISCHARGE     PIC X(5).
           05  COMI-VESSEL-NAME           PIC X(40).
           05  COMI-SURVEYOR-REF          PIC X(12).
           05  COMI-CARGO-CLASS           PIC X(4).
           05  COMI-BROKER-REF            PIC X(14).
           05  COMI-PRIORITY              PIC S9(9) COMP.
           05  COMI-UPDATED-TS            PIC X(26).
           05  COMI-SETTLEMENT-DATE       PIC 9(8).
           05  COMI-SETTLEMENT-DATE-R REDEFINES COMI-SETTLEMENT-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMI-FILLER          PIC X(22).
