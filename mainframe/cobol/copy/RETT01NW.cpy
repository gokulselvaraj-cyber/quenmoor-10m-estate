      * ==================================================================
      * COPYBOOK : RETT01NW - APAC TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT01NW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(12).
           05  RETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETT-SURVEYOR-REF          PIC X(12).
           05  RETT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-VESSEL-NAME           PIC X(40).
           05  RETT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETT-PORT-OF-DISCHARGE     PIC X(5).
           05  RETT-PERIL-CODE            PIC X(4).
           05  RETT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETT-FILLER          PIC X(36).
