      * ==================================================================
      * COPYBOOK : LIMR06FE - AMER1REINSURANCE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMR06FE.
           05  LIMR-REC-TYPE        PIC X(2).
           05  LIMR-LIMIT-NO              PIC X(12).
           05  LIMR-REINSURANCE-REF       PIC X(16).
           05  LIMR-LINE-COUNT            PIC S9(9) COMP.
           05  LIMR-QUANTITY              PIC S9(9) COMP.
           05  LIMR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMR-TREATY-REF            PIC X(12).
           05  LIMR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMR-CREATED-TS            PIC X(26).
           05  LIMR-BROKER-REF            PIC X(14).
           05  LIMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMR-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMR-VOYAGE-REF            PIC X(16).
           05  LIMR-SURVEYOR-REF          PIC X(12).
           05  LIMR-FILLER          PIC X(18).
