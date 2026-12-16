      * ==================================================================
      * COPYBOOK : VESH02SD - IBERIA HULL VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESH02SD.
           05  VESH-REC-TYPE        PIC X(2).
           05  VESH-VESSEL-NO             PIC X(12).
           05  VESH-HULL-REF              PIC X(16).
           05  VESH-CREATED-BY            PIC X(12).
           05  VESH-UPDATED-TS            PIC X(26).
           05  VESH-CREATED-TS            PIC X(26).
           05  VESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESH-SETTLEMENT-DATE       PIC 9(8).
           05  VESH-SETTLEMENT-DATE-R REDEFINES VESH-SETTLEMENT-DATE.
               10  VESH-YYYY  PIC 9(4).
               10  VESH-MM    PIC 99.
               10  VESH-DD    PIC 99.
           05  VESH-INSURED-NAME          PIC X(60).
           05  VESH-PRIORITY              PIC S9(9) COMP.
           05  VESH-PORT-OF-LOADING       PIC X(5).
           05  VESH-VOYAGE-REF            PIC X(16).
           05  VESH-FILLER          PIC X(29).
