      * ==================================================================
      * COPYBOOK : INSS082M - GULF1STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS082M.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-COUNTRY-CODE          PIC X(2).
           05  INSS-CANCELLED-FLAG        PIC X.
           05  INSS-BROKER-REF            PIC X(14).
           05  INSS-PRIORITY              PIC S9(9) COMP.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-PERIL-CODE            PIC X(4).
           05  INSS-FILLER          PIC X(38).
