      * ==================================================================
      * COPYBOOK : VOYL01YC - AMER LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL01YC.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(16).
           05  VOYL-BROKER-REF            PIC X(14).
           05  VOYL-CREATED-TS            PIC X(26).
           05  VOYL-COUNTRY-CODE          PIC X(2).
           05  VOYL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYL-PERIL-CODE            PIC X(4).
           05  VOYL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYL-REMARKS               PIC X(120).
           05  VOYL-EXPIRY-DATE           PIC 9(8).
           05  VOYL-EXPIRY-DATE-R REDEFINES VOYL-EXPIRY-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYL-LIEN-FLAG             PIC X.
           05  VOYL-STATUS-CODE           PIC X(3).
           05  VOYL-QUANTITY              PIC S9(9) COMP.
           05  VOYL-FILLER          PIC X(28).
