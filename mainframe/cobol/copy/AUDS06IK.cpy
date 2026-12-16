      * ==================================================================
      * COPYBOOK : AUDS06IK - AMER1STORAGE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDS06IK.
           05  AUDS-REC-TYPE        PIC X(2).
           05  AUDS-AUDIT-NO              PIC X(12).
           05  AUDS-STORAGE-REF           PIC X(12).
           05  AUDS-TREATY-REF            PIC X(12).
           05  AUDS-PORT-OF-LOADING       PIC X(5).
           05  AUDS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDS-PRIORITY              PIC S9(9) COMP.
           05  AUDS-CARGO-CLASS           PIC X(4).
           05  AUDS-COUNTRY-CODE          PIC X(2).
           05  AUDS-CREATED-BY            PIC X(12).
           05  AUDS-FILLER          PIC X(36).
