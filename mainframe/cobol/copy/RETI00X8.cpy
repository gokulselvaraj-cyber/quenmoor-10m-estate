      * ==================================================================
      * COPYBOOK : RETI00X8 - EMEA INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI00X8.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(16).
           05  RETI-COUNTRY-CODE          PIC X(2).
           05  RETI-REMARKS               PIC X(120).
           05  RETI-SETTLEMENT-DATE       PIC 9(8).
           05  RETI-SETTLEMENT-DATE-R REDEFINES RETI-SETTLEMENT-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETI-VESSEL-NAME           PIC X(40).
           05  RETI-VOYAGE-REF            PIC X(16).
           05  RETI-CREATED-BY            PIC X(12).
           05  RETI-BROKER-REF            PIC X(14).
           05  RETI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETI-PRIORITY              PIC S9(9) COMP.
           05  RETI-FILLER          PIC X(36).
