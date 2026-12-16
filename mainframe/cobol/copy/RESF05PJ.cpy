      * ==================================================================
      * COPYBOOK : RESF05PJ - APAC1FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF05PJ.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(12).
           05  RESF-SURVEYOR-REF          PIC X(12).
           05  RESF-PORT-OF-LOADING       PIC X(5).
           05  RESF-REMARKS               PIC X(120).
           05  RESF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESF-LIEN-FLAG             PIC X.
           05  RESF-INSURED-NAME          PIC X(60).
           05  RESF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESF-PERIL-CODE            PIC X(4).
           05  RESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESF-FILLER          PIC X(23).
