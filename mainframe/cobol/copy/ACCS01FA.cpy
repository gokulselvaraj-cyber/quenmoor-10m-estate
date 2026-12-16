      * ==================================================================
      * COPYBOOK : ACCS01FA - APAC STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS01FA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(16).
           05  ACCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCS-LIEN-FLAG             PIC X.
           05  ACCS-APPROVED-FLAG         PIC X.
           05  ACCS-QUANTITY              PIC S9(9) COMP.
           05  ACCS-VOYAGE-REF            PIC X(16).
           05  ACCS-CANCELLED-FLAG        PIC X.
           05  ACCS-PRIORITY              PIC S9(9) COMP.
           05  ACCS-REMARKS               PIC X(120).
           05  ACCS-FILLER          PIC X(38).
