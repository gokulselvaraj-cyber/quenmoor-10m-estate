      * ==================================================================
      * COPYBOOK : AUDS07MK - IBERIA1STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS07MK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(12).
           05  AUDS-PRIORITY              PIC S9(9) COMP.
           05  AUDS-TREATY-REF            PIC X(12).
           05  AUDS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDS-VESSEL-NAME           PIC X(40).
           05  AUDS-STATUS-CODE           PIC X(3).
           05  AUDS-QUANTITY              PIC S9(9) COMP.
           05  AUDS-CREATED-BY            PIC X(12).
           05  AUDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDS-SURVEYOR-REF          PIC X(12).
           05  AUDS-PORT-OF-LOADING       PIC X(5).
           05  AUDS-CURRENCY-CODE         PIC X(3).
           05  AUDS-LIEN-FLAG             PIC X.
           05  AUDS-FILLER          PIC X(36).
