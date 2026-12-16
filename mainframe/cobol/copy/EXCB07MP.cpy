      * ==================================================================
      * COPYBOOK : EXCB07MP - IBERIA1BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB07MP.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(10).
           05  EXCB-CONTACT-EMAIL         PIC X(80).
           05  EXCB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCB-EXPIRY-DATE           PIC 9(8).
           05  EXCB-EXPIRY-DATE-R REDEFINES EXCB-EXPIRY-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-INSURED-NAME          PIC X(60).
           05  EXCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCB-VOYAGE-REF            PIC X(16).
           05  EXCB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCB-CREATED-BY            PIC X(12).
           05  EXCB-FILLER          PIC X(17).
