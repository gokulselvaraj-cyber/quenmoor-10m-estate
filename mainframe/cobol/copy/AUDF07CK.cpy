      * ==================================================================
      * COPYBOOK : AUDF07CK - IBERIA1FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF07CK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(16).
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-REMARKS               PIC X(120).
           05  AUDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDF-PRIORITY              PIC S9(9) COMP.
           05  AUDF-TREATY-REF            PIC X(12).
           05  AUDF-CONTACT-EMAIL         PIC X(80).
           05  AUDF-LIEN-FLAG             PIC X.
           05  AUDF-CREATED-BY            PIC X(12).
           05  AUDF-FILLER          PIC X(36).
