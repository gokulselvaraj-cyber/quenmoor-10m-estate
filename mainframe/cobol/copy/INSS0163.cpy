      * ==================================================================
      * COPYBOOK : INSS0163 - APAC STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS0163.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(10).
           05  INSS-INSURED-NAME          PIC X(60).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSS-PRIORITY              PIC S9(9) COMP.
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-SURVEYOR-REF          PIC X(12).
           05  INSS-LIEN-FLAG             PIC X.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-CREATED-BY            PIC X(12).
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-FILLER          PIC X(19).
