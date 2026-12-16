      * ==================================================================
      * COPYBOOK : SLIB0445 - BALTIC BROKER SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIB0445.
           05  SLIB-REC-TYPE        PIC X(2).
           05  SLIB-SLIP-NO               PIC X(12).
           05  SLIB-BROKER-REF            PIC X(12).
           05  SLIB-VOYAGE-REF            PIC X(16).
           05  SLIB-TREATY-REF            PIC X(12).
           05  SLIB-INSURED-NAME          PIC X(60).
           05  SLIB-VESSEL-NAME           PIC X(40).
           05  SLIB-PORT-OF-DISCHARGE     PIC X(5).
           05  SLIB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLIB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIB-LIEN-FLAG             PIC X.
           05  SLIB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIB-SURVEYOR-REF          PIC X(12).
           05  SLIB-PORT-OF-LOADING       PIC X(5).
           05  SLIB-QUANTITY              PIC S9(9) COMP.
           05  SLIB-FILLER          PIC X(21).
