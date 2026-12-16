      * ==================================================================
      * COPYBOOK : AUDF01SK - AMER FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF01SK.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(16).
           05  AUDF-CONTACT-EMAIL         PIC X(80).
           05  AUDF-VESSEL-NAME           PIC X(40).
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-VOYAGE-REF            PIC X(16).
           05  AUDF-LINE-COUNT            PIC S9(9) COMP.
           05  AUDF-STATUS-CODE           PIC X(3).
           05  AUDF-PRIORITY              PIC S9(9) COMP.
           05  AUDF-COUNTRY-CODE          PIC X(2).
           05  AUDF-CREATED-BY            PIC X(12).
           05  AUDF-UPDATED-TS            PIC X(26).
           05  AUDF-FILLER          PIC X(36).
