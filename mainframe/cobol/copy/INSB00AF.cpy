      * ==================================================================
      * COPYBOOK : INSB00AF - BROKER INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSB00AF.
           05  INSB-REC-TYPE        PIC X(2).
           05  INSB-INSURED-NO            PIC X(12).
           05  INSB-BROKER-REF            PIC X(12).
           05  INSB-APPROVED-FLAG         PIC X.
           05  INSB-VOYAGE-REF            PIC X(16).
           05  INSB-REMARKS               PIC X(120).
           05  INSB-CREATED-TS            PIC X(26).
           05  INSB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSB-CREATED-BY            PIC X(12).
           05  INSB-CONTACT-EMAIL         PIC X(80).
           05  INSB-COUNTRY-CODE          PIC X(2).
           05  INSB-INSURED-NAME          PIC X(60).
           05  INSB-FILLER          PIC X(31).
