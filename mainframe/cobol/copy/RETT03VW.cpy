      * ==================================================================
      * COPYBOOK : RETT03VW - GULF TRANSIT RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETT03VW.
           05  RETT-REC-TYPE        PIC X(2).
           05  RETT-RETROCESSION-NO       PIC X(12).
           05  RETT-TRANSIT-REF           PIC X(16).
           05  RETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETT-PRIORITY              PIC S9(9) COMP.
           05  RETT-CURRENCY-CODE         PIC X(3).
           05  RETT-REMARKS               PIC X(120).
           05  RETT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETT-CONTACT-EMAIL         PIC X(80).
           05  RETT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETT-SURVEYOR-REF          PIC X(12).
           05  RETT-VOYAGE-REF            PIC X(16).
           05  RETT-TREATY-REF            PIC X(12).
           05  RETT-VESSEL-NAME           PIC X(40).
           05  RETT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETT-FILLER          PIC X(36).
