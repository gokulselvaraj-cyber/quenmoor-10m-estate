      * ==================================================================
      * COPYBOOK : SETT00RR - EMEA TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT00RR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(10).
           05  SETT-CANCELLED-FLAG        PIC X.
           05  SETT-UPDATED-TS            PIC X(26).
           05  SETT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETT-CREATED-TS            PIC X(26).
           05  SETT-PRIORITY              PIC S9(9) COMP.
           05  SETT-CONTACT-EMAIL         PIC X(80).
           05  SETT-QUANTITY              PIC S9(9) COMP.
           05  SETT-PORT-OF-DISCHARGE     PIC X(5).
           05  SETT-SURVEYOR-REF          PIC X(12).
           05  SETT-COUNTRY-CODE          PIC X(2).
           05  SETT-FILLER          PIC X(31).
