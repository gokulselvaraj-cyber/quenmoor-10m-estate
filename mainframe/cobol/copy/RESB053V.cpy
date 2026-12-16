      * ==================================================================
      * COPYBOOK : RESB053V - EMEA1BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB053V.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(16).
           05  RESB-QUANTITY              PIC S9(9) COMP.
           05  RESB-CREATED-TS            PIC X(26).
           05  RESB-PERIL-CODE            PIC X(4).
           05  RESB-VESSEL-NAME           PIC X(40).
           05  RESB-PORT-OF-LOADING       PIC X(5).
           05  RESB-LIEN-FLAG             PIC X.
           05  RESB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESB-FILLER          PIC X(35).
