      * ==================================================================
      * COPYBOOK : PRES04YT - LEVANT STORAGE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRES04YT.
           05  PRES-REC-TYPE        PIC X(2).
           05  PRES-PREMIUM-NO            PIC X(12).
           05  PRES-STORAGE-REF           PIC X(10).
           05  PRES-PORT-OF-DISCHARGE     PIC X(5).
           05  PRES-PERIL-CODE            PIC X(4).
           05  PRES-CREATED-BY            PIC X(12).
           05  PRES-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRES-BROKER-REF            PIC X(14).
           05  PRES-SURVEYOR-REF          PIC X(12).
           05  PRES-UPDATED-TS            PIC X(26).
           05  PRES-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PRES-VOYAGE-REF            PIC X(16).
           05  PRES-FILLER          PIC X(21).
