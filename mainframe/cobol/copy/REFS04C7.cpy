      * ==================================================================
      * COPYBOOK : REFS04C7 - BALTIC STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS04C7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-TREATY-REF            PIC X(12).
           05  REFS-CONTACT-EMAIL         PIC X(80).
           05  REFS-VESSEL-NAME           PIC X(40).
           05  REFS-REMARKS               PIC X(120).
           05  REFS-PORT-OF-DISCHARGE     PIC X(5).
           05  REFS-VOYAGE-REF            PIC X(16).
           05  REFS-SURVEYOR-REF          PIC X(12).
           05  REFS-FILLER          PIC X(23).
