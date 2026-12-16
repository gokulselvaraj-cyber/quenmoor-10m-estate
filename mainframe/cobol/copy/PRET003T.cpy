      * ==================================================================
      * COPYBOOK : PRET003T - TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET003T.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(16).
           05  PRET-COUNTRY-CODE          PIC X(2).
           05  PRET-CREATED-BY            PIC X(12).
           05  PRET-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRET-SURVEYOR-REF          PIC X(12).
           05  PRET-CREATED-TS            PIC X(26).
           05  PRET-BROKER-REF            PIC X(14).
           05  PRET-STATUS-CODE           PIC X(3).
           05  PRET-LINE-COUNT            PIC S9(9) COMP.
           05  PRET-PRIORITY              PIC S9(9) COMP.
           05  PRET-FILLER          PIC X(33).
