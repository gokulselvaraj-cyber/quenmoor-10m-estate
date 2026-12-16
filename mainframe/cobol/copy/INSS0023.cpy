      * ==================================================================
      * COPYBOOK : INSS0023 - STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS0023.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-REMARKS               PIC X(120).
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-COUNTRY-CODE          PIC X(2).
           05  INSS-LIEN-FLAG             PIC X.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-FILLER          PIC X(19).
