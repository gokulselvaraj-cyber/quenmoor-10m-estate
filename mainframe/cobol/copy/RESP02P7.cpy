      * ==================================================================
      * COPYBOOK : RESP02P7 - NORDIC PROJECT RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESP02P7.
           05  RESP-REC-TYPE        PIC X(2).
           05  RESP-RESERVE-NO            PIC X(12).
           05  RESP-PROJECT-REF           PIC X(12).
           05  RESP-PRIORITY              PIC S9(9) COMP.
           05  RESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESP-LIEN-FLAG             PIC X.
           05  RESP-COUNTRY-CODE          PIC X(2).
           05  RESP-CREATED-TS            PIC X(26).
           05  RESP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESP-BROKER-REF            PIC X(14).
           05  RESP-PORT-OF-DISCHARGE     PIC X(5).
           05  RESP-SETTLEMENT-DATE       PIC 9(8).
           05  RESP-SETTLEMENT-DATE-R REDEFINES RESP-SETTLEMENT-DATE.
               10  RESP-YYYY  PIC 9(4).
               10  RESP-MM    PIC 99.
               10  RESP-DD    PIC 99.
           05  RESP-STATUS-CODE           PIC X(3).
           05  RESP-LINE-COUNT            PIC S9(9) COMP.
           05  RESP-FILLER          PIC X(35).
