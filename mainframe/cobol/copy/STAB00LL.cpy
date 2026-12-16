      * ==================================================================
      * COPYBOOK : STAB00LL - EMEA BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB00LL.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(10).
           05  STAB-REMARKS               PIC X(120).
           05  STAB-VOYAGE-REF            PIC X(16).
           05  STAB-QUANTITY              PIC S9(9) COMP.
           05  STAB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAB-APPROVED-FLAG         PIC X.
           05  STAB-VESSEL-NAME           PIC X(40).
           05  STAB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAB-FILLER          PIC X(25).
