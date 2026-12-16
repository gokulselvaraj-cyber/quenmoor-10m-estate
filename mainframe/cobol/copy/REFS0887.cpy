      * ==================================================================
      * COPYBOOK : REFS0887 - GULF1STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS0887.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-PORT-OF-LOADING       PIC X(5).
           05  REFS-LIEN-FLAG             PIC X.
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-BROKER-REF            PIC X(14).
           05  REFS-APPROVED-FLAG         PIC X.
           05  REFS-PORT-OF-DISCHARGE     PIC X(5).
           05  REFS-VESSEL-NAME           PIC X(40).
           05  REFS-FILLER          PIC X(23).
