      * ==================================================================
      * COPYBOOK : LIMF02MQ - NORDIC FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF02MQ.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(12).
           05  LIMF-LINE-COUNT            PIC S9(9) COMP.
           05  LIMF-STATUS-CODE           PIC X(3).
           05  LIMF-SURVEYOR-REF          PIC X(12).
           05  LIMF-CREATED-TS            PIC X(26).
           05  LIMF-EXPIRY-DATE           PIC 9(8).
           05  LIMF-EXPIRY-DATE-R REDEFINES LIMF-EXPIRY-DATE.
               10  LIMF-YYYY  PIC 9(4).
               10  LIMF-MM    PIC 99.
               10  LIMF-DD    PIC 99.
           05  LIMF-COUNTRY-CODE          PIC X(2).
           05  LIMF-PORT-OF-LOADING       PIC X(5).
           05  LIMF-FILLER          PIC X(18).
