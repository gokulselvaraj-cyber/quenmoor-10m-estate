      * ==================================================================
      * COPYBOOK : CONS01YY - AMER STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS01YY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONS-APPROVED-FLAG         PIC X.
           05  CONS-TREATY-REF            PIC X(12).
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-UPDATED-TS            PIC X(26).
           05  CONS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONS-FILLER          PIC X(26).
