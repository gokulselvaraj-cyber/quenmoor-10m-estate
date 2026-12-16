      * ==================================================================
      * COPYBOOK : RETT04FW - BALTIC TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT04FW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(12).
           05  RETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETT-VOYAGE-REF            PIC X(16).
           05  RETT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETT-STATUS-CODE           PIC X(3).
           05  RETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-CARGO-CLASS           PIC X(4).
           05  RETT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-REMARKS               PIC X(120).
           05  RETT-LIEN-FLAG             PIC X.
           05  RETT-FILLER          PIC X(36).
