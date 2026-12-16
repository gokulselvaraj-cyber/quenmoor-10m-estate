      * ==================================================================
      * COPYBOOK : CERP03MN - GULF PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP03MN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(12).
           05  CERP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERP-LIEN-FLAG             PIC X.
           05  CERP-QUANTITY              PIC S9(9) COMP.
           05  CERP-PRIORITY              PIC S9(9) COMP.
           05  CERP-REMARKS               PIC X(120).
           05  CERP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERP-INSURED-NAME          PIC X(60).
           05  CERP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERP-FILLER          PIC X(39).
