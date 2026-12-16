      * ==================================================================
      * COPYBOOK : RETT07RW - IBERIA1TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT07RW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(10).
           05  RETT-COUNTRY-CODE          PIC X(2).
           05  RETT-LIEN-FLAG             PIC X.
           05  RETT-LINE-COUNT            PIC S9(9) COMP.
           05  RETT-CARGO-CLASS           PIC X(4).
           05  RETT-BROKER-REF            PIC X(14).
           05  RETT-PORT-OF-DISCHARGE     PIC X(5).
           05  RETT-VOYAGE-REF            PIC X(16).
           05  RETT-QUANTITY              PIC S9(9) COMP.
           05  RETT-SURVEYOR-REF          PIC X(12).
           05  RETT-INSURED-NAME          PIC X(60).
           05  RETT-UPDATED-TS            PIC X(26).
           05  RETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-FILLER          PIC X(36).
