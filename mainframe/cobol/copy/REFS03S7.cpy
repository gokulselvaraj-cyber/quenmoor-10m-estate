      * ==================================================================
      * COPYBOOK : REFS03S7 - GULF STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS03S7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-UPDATED-TS            PIC X(26).
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-QUANTITY              PIC S9(9) COMP.
           05  REFS-STATUS-CODE           PIC X(3).
           05  REFS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFS-SURVEYOR-REF          PIC X(12).
           05  REFS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-FILLER          PIC X(23).
