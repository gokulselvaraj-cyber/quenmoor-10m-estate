      * ==================================================================
      * COPYBOOK : BORL01J9 - APAC LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL01J9.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(12).
           05  BORL-CREATED-BY            PIC X(12).
           05  BORL-LIEN-FLAG             PIC X.
           05  BORL-QUANTITY              PIC S9(9) COMP.
           05  BORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORL-CREATED-TS            PIC X(26).
           05  BORL-REMARKS               PIC X(120).
           05  BORL-PORT-OF-DISCHARGE     PIC X(5).
           05  BORL-PRIORITY              PIC S9(9) COMP.
           05  BORL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORL-PORT-OF-LOADING       PIC X(5).
           05  BORL-TREATY-REF            PIC X(12).
           05  BORL-FILLER          PIC X(37).
