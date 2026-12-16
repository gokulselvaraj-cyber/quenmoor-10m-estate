      * ==================================================================
      * COPYBOOK : RESF019J - APAC FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF019J.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(10).
           05  RESF-PRIORITY              PIC S9(9) COMP.
           05  RESF-UPDATED-TS            PIC X(26).
           05  RESF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESF-PORT-OF-LOADING       PIC X(5).
           05  RESF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESF-PERIL-CODE            PIC X(4).
           05  RESF-QUANTITY              PIC S9(9) COMP.
           05  RESF-STATUS-CODE           PIC X(3).
           05  RESF-VOYAGE-REF            PIC X(16).
           05  RESF-LIEN-FLAG             PIC X.
           05  RESF-CONTACT-EMAIL         PIC X(80).
           05  RESF-FILLER          PIC X(23).
