      * ==================================================================
      * COPYBOOK : VOYI07DC - IBERIA1INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI07DC.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(12).
           05  VOYI-QUANTITY              PIC S9(9) COMP.
           05  VOYI-LIEN-FLAG             PIC X.
           05  VOYI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-TREATY-REF            PIC X(12).
           05  VOYI-APPROVED-FLAG         PIC X.
           05  VOYI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VOYI-UPDATED-TS            PIC X(26).
           05  VOYI-FILLER          PIC X(16).
