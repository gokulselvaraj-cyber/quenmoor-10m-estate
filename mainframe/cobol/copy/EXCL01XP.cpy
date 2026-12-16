      * ==================================================================
      * COPYBOOK : EXCL01XP - AMER LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL01XP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(16).
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-VESSEL-NAME           PIC X(40).
           05  EXCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-UPDATED-TS            PIC X(26).
           05  EXCL-CONTACT-EMAIL         PIC X(80).
           05  EXCL-PERIL-CODE            PIC X(4).
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-COUNTRY-CODE          PIC X(2).
           05  EXCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-FILLER          PIC X(29).
