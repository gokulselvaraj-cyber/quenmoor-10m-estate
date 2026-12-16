      * ==================================================================
      * COPYBOOK : AUDS072K - NORDIC1STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS072K.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(16).
           05  AUDS-QUANTITY              PIC S9(9) COMP.
           05  AUDS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDS-VESSEL-NAME           PIC X(40).
           05  AUDS-REMARKS               PIC X(120).
           05  AUDS-CONTACT-EMAIL         PIC X(80).
           05  AUDS-SURVEYOR-REF          PIC X(12).
           05  AUDS-FILLER          PIC X(36).
