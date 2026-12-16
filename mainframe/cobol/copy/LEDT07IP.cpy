      * ==================================================================
      * COPYBOOK : LEDT07IP - IBERIA1TRANSIT LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDT07IP.
           05  LEDT-REC-TYPE        PIC X(2).
           05  LEDT-LEDGER-NO             PIC X(12).
           05  LEDT-TRANSIT-REF           PIC X(12).
           05  LEDT-SURVEYOR-REF          PIC X(12).
           05  LEDT-LIEN-FLAG             PIC X.
           05  LEDT-PERIL-CODE            PIC X(4).
           05  LEDT-BROKER-REF            PIC X(14).
           05  LEDT-REMARKS               PIC X(120).
           05  LEDT-VOYAGE-REF            PIC X(16).
           05  LEDT-CARGO-CLASS           PIC X(4).
           05  LEDT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDT-CANCELLED-FLAG        PIC X.
           05  LEDT-FILLER          PIC X(17).
