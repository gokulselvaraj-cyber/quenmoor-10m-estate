      * ==================================================================
      * COPYBOOK : AUDF04KK - LEVANT FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF04KK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(16).
           05  AUDF-VESSEL-NAME           PIC X(40).
           05  AUDF-COUNTRY-CODE          PIC X(2).
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDF-SURVEYOR-REF          PIC X(12).
           05  AUDF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDF-FILLER          PIC X(36).
