      * ==================================================================
      * COPYBOOK : RESB067V - AMER1BROKER RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESB067V.
           05  RESB-REC-TYPE        PIC X(2).
           05  RESB-RESERVE-NO            PIC X(12).
           05  RESB-BROKER-REF            PIC X(10).
           05  RESB-LIEN-FLAG             PIC X.
           05  RESB-VOYAGE-REF            PIC X(16).
           05  RESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESB-PORT-OF-LOADING       PIC X(5).
           05  RESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESB-PERIL-CODE            PIC X(4).
           05  RESB-SURVEYOR-REF          PIC X(12).
           05  RESB-CREATED-BY            PIC X(12).
           05  RESB-UPDATED-TS            PIC X(26).
           05  RESB-FILLER          PIC X(35).
