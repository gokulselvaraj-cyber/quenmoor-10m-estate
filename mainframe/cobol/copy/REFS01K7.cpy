      * ==================================================================
      * COPYBOOK : REFS01K7 - APAC STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS01K7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(12).
           05  REFS-PERIL-CODE            PIC X(4).
           05  REFS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-QUANTITY              PIC S9(9) COMP.
           05  REFS-CANCELLED-FLAG        PIC X.
           05  REFS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFS-STATUS-CODE           PIC X(3).
           05  REFS-BROKER-REF            PIC X(14).
           05  REFS-VESSEL-NAME           PIC X(40).
           05  REFS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-PRIORITY              PIC S9(9) COMP.
           05  REFS-FILLER          PIC X(23).
