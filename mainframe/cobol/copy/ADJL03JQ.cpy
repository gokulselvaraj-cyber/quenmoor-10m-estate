      * ==================================================================
      * COPYBOOK : ADJL03JQ - GULF LIABILITY ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJL03JQ.
           05  ADJL-REC-TYPE        PIC X(2).
           05  ADJL-ADJUSTER-NO           PIC X(12).
           05  ADJL-LIABILITY-REF         PIC X(16).
           05  ADJL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJL-EXPIRY-DATE           PIC 9(8).
           05  ADJL-EXPIRY-DATE-R REDEFINES ADJL-EXPIRY-DATE.
               10  ADJL-YYYY  PIC 9(4).
               10  ADJL-MM    PIC 99.
               10  ADJL-DD    PIC 99.
           05  ADJL-CREATED-TS            PIC X(26).
           05  ADJL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJL-APPROVED-FLAG         PIC X.
           05  ADJL-BROKER-REF            PIC X(14).
           05  ADJL-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJL-CONTACT-EMAIL         PIC X(80).
           05  ADJL-VOYAGE-REF            PIC X(16).
           05  ADJL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJL-FILLER          PIC X(30).
