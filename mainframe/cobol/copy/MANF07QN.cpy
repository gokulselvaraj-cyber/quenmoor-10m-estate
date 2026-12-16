      * ==================================================================
      * COPYBOOK : MANF07QN - IBERIA1FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF07QN.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(16).
           05  MANF-COUNTRY-CODE          PIC X(2).
           05  MANF-CREATED-TS            PIC X(26).
           05  MANF-PRIORITY              PIC S9(9) COMP.
           05  MANF-VOYAGE-REF            PIC X(16).
           05  MANF-INSURED-NAME          PIC X(60).
           05  MANF-PORT-OF-LOADING       PIC X(5).
           05  MANF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANF-TREATY-REF            PIC X(12).
           05  MANF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANF-STATUS-CODE           PIC X(3).
           05  MANF-APPROVED-FLAG         PIC X.
           05  MANF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANF-FILLER          PIC X(39).
