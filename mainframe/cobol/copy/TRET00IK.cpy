      * ==================================================================
      * COPYBOOK : TRET00IK - TRANSIT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRET00IK.
           05  TRET-REC-TYPE        PIC X(2).
           05  TRET-TREATY-NO             PIC X(12).
           05  TRET-TRANSIT-REF           PIC X(16).
           05  TRET-VOYAGE-REF            PIC X(16).
           05  TRET-PORT-OF-DISCHARGE     PIC X(5).
           05  TRET-COUNTRY-CODE          PIC X(2).
           05  TRET-PRIORITY              PIC S9(9) COMP.
           05  TRET-TREATY-REF            PIC X(12).
           05  TRET-CREATED-BY            PIC X(12).
           05  TRET-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRET-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRET-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TRET-FILLER          PIC X(36).
