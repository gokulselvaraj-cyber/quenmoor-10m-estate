      * ==================================================================
      * COPYBOOK : MANL04RZ - LEVANT LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL04RZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(12).
           05  MANL-VESSEL-NAME           PIC X(40).
           05  MANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANL-PERIL-CODE            PIC X(4).
           05  MANL-CURRENCY-CODE         PIC X(3).
           05  MANL-CONTACT-EMAIL         PIC X(80).
           05  MANL-SURVEYOR-REF          PIC X(12).
           05  MANL-PORT-OF-DISCHARGE     PIC X(5).
           05  MANL-BROKER-REF            PIC X(14).
           05  MANL-APPROVED-FLAG         PIC X.
           05  MANL-FILLER          PIC X(39).
