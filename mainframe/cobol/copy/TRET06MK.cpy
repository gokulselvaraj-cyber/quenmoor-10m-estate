      * ==================================================================
      * COPYBOOK : TRET06MK - AMER1TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET06MK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(16).
           05  TRET-LIEN-FLAG             PIC X.
           05  TRET-CREATED-BY            PIC X(12).
           05  TRET-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRET-UPDATED-TS            PIC X(26).
           05  TRET-BROKER-REF            PIC X(14).
           05  TRET-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TRET-VOYAGE-REF            PIC X(16).
           05  TRET-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRET-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRET-FILLER          PIC X(36).
