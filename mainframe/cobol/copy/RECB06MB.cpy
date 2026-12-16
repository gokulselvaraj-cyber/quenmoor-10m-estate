      * ==================================================================
      * COPYBOOK : RECB06MB - AMER1BROKER RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB06MB.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECONCILIATION-NO     PIC X(12).
           05  RECB-BROKER-REF            PIC X(16).
           05  RECB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECB-PERIL-CODE            PIC X(4).
           05  RECB-PORT-OF-DISCHARGE     PIC X(5).
           05  RECB-EXPIRY-DATE           PIC 9(8).
           05  RECB-EXPIRY-DATE-R REDEFINES RECB-EXPIRY-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECB-REMARKS               PIC X(120).
           05  RECB-QUANTITY              PIC S9(9) COMP.
           05  RECB-CREATED-TS            PIC X(26).
           05  RECB-VESSEL-NAME           PIC X(40).
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-LIEN-FLAG             PIC X.
           05  RECB-FILLER          PIC X(27).
