      * ==================================================================
      * COPYBOOK : REFS04W7 - LEVANT STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS04W7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-REMARKS               PIC X(120).
           05  REFS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-COUNTRY-CODE          PIC X(2).
           05  REFS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFS-PRIORITY              PIC S9(9) COMP.
           05  REFS-STATUS-CODE           PIC X(3).
           05  REFS-CREATED-TS            PIC X(26).
           05  REFS-CURRENCY-CODE         PIC X(3).
           05  REFS-PORT-OF-DISCHARGE     PIC X(5).
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-FILLER          PIC X(23).
