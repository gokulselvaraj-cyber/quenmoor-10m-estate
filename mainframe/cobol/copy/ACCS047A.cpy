      * ==================================================================
      * COPYBOOK : ACCS047A - BALTIC STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS047A.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(16).
           05  ACCS-COUNTRY-CODE          PIC X(2).
           05  ACCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCS-PRIORITY              PIC S9(9) COMP.
           05  ACCS-CURRENCY-CODE         PIC X(3).
           05  ACCS-CREATED-TS            PIC X(26).
           05  ACCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCS-CREATED-BY            PIC X(12).
           05  ACCS-VESSEL-NAME           PIC X(40).
           05  ACCS-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCS-TREATY-REF            PIC X(12).
           05  ACCS-FILLER          PIC X(38).
