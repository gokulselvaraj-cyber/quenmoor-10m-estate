      * ==================================================================
      * COPYBOOK : ENDT03ZH - BALTIC TRANSIT ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDT03ZH.
           05  ENDT-REC-TYPE        PIC X(2).
           05  ENDT-ENDORSEMENT-NO        PIC X(12).
           05  ENDT-TRANSIT-REF           PIC X(10).
           05  ENDT-PORT-OF-LOADING       PIC X(5).
           05  ENDT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDT-VOYAGE-REF            PIC X(16).
           05  ENDT-PERIL-CODE            PIC X(4).
           05  ENDT-CONTACT-EMAIL         PIC X(80).
           05  ENDT-VESSEL-NAME           PIC X(40).
           05  ENDT-QUANTITY              PIC S9(9) COMP.
           05  ENDT-FILLER          PIC X(21).
