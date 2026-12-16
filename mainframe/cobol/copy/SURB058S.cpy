      * ==================================================================
      * COPYBOOK : SURB058S - EMEA1BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB058S.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(16).
           05  SURB-UPDATED-TS            PIC X(26).
           05  SURB-QUANTITY              PIC S9(9) COMP.
           05  SURB-INSURED-NAME          PIC X(60).
           05  SURB-PRIORITY              PIC S9(9) COMP.
           05  SURB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURB-LIEN-FLAG             PIC X.
           05  SURB-CURRENCY-CODE         PIC X(3).
           05  SURB-REMARKS               PIC X(120).
           05  SURB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURB-FILLER          PIC X(20).
