      * ==================================================================
      * COPYBOOK : SLIF03LT - GULF FLEET SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIF03LT.
           05  SLIF-REC-TYPE        PIC X(2).
           05  SLIF-SLIP-NO               PIC X(12).
           05  SLIF-FLEET-REF             PIC X(12).
           05  SLIF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIF-INSURED-NAME          PIC X(60).
           05  SLIF-QUANTITY              PIC S9(9) COMP.
           05  SLIF-LINE-COUNT            PIC S9(9) COMP.
           05  SLIF-LIEN-FLAG             PIC X.
           05  SLIF-STATUS-CODE           PIC X(3).
           05  SLIF-PRIORITY              PIC S9(9) COMP.
           05  SLIF-VESSEL-NAME           PIC X(40).
           05  SLIF-UPDATED-TS            PIC X(26).
           05  SLIF-PORT-OF-LOADING       PIC X(5).
           05  SLIF-CREATED-BY            PIC X(12).
           05  SLIF-VOYAGE-REF            PIC X(16).
           05  SLIF-FILLER          PIC X(33).
