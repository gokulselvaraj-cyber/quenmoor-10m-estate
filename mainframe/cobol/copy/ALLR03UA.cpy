      * ==================================================================
      * COPYBOOK : ALLR03UA - GULF REINSURANCE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLR03UA.
           05  ALLR-REC-TYPE        PIC X(2).
           05  ALLR-ALLOCATION-NO         PIC X(12).
           05  ALLR-REINSURANCE-REF       PIC X(12).
           05  ALLR-STATUS-CODE           PIC X(3).
           05  ALLR-APPROVED-FLAG         PIC X.
           05  ALLR-VOYAGE-REF            PIC X(16).
           05  ALLR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ALLR-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLR-BROKER-REF            PIC X(14).
           05  ALLR-SURVEYOR-REF          PIC X(12).
           05  ALLR-CONTACT-EMAIL         PIC X(80).
           05  ALLR-FILLER          PIC X(26).
