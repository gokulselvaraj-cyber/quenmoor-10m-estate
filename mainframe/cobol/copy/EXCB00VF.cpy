      * ==================================================================
      * COPYBOOK : EXCB00VF - EMEA BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB00VF.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(16).
           05  EXCB-CREATED-BY            PIC X(12).
           05  EXCB-QUANTITY              PIC S9(9) COMP.
           05  EXCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCB-STATUS-CODE           PIC X(3).
           05  EXCB-LIEN-FLAG             PIC X.
           05  EXCB-CANCELLED-FLAG        PIC X.
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-CURRENCY-CODE         PIC X(3).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-VOYAGE-REF            PIC X(16).
           05  EXCB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCB-FILLER          PIC X(19).
