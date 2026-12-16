      * ==================================================================
      * COPYBOOK : PERS04BV - BALTIC STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS04BV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(10).
           05  PERS-REMARKS               PIC X(120).
           05  PERS-STATUS-CODE           PIC X(3).
           05  PERS-CONTACT-EMAIL         PIC X(80).
           05  PERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERS-CURRENCY-CODE         PIC X(3).
           05  PERS-VESSEL-NAME           PIC X(40).
           05  PERS-SURVEYOR-REF          PIC X(12).
           05  PERS-UPDATED-TS            PIC X(26).
           05  PERS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERS-INSURED-NAME          PIC X(60).
           05  PERS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERS-FILLER          PIC X(35).
